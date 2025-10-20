#include <iostream>
#include <vector>
#include <mpi.h>
#include <CL/cl.h>
#include <fstream>
#include <chrono>
#include <random>

using namespace std;
using namespace std::chrono;

const char* matrixMultKernel = R"CLC(
    __kernel void matrixMultiply(__global int* A, __global int* B, __global int* sC, int N) {
        int i = get_global_id(0);
        int j = get_global_id(1);
        int sum = 0;
        for (int k = 0; k < N; ++k) {
            sum += A[i * N + k] * B[k * N + j];
        }
        C[i * N + j] = sum;
    }
)CLC";

void openCLMatrixMultiply(vector<vector<int>>& A, vector<vector<int>>& B, vector<vector<int>>& C, int N, int startRow, int endRow) {

    cl::Buffer bufferA(context, CL_MEM_READ_ONLY, N * N * sizeof(int));
    cl::Buffer bufferB(context, CL_MEM_READ_ONLY, N * N * sizeof(int));
    cl::Buffer bufferC(context, CL_MEM_WRITE_ONLY, N * N * sizeof(int));

    queue.enqueueWriteBuffer(bufferA, CL_TRUE, 0, N * N * sizeof(int), &A[0][0]);
    queue.enqueueWriteBuffer(bufferB, CL_TRUE, 0, N * N * sizeof(int), &B[0][0]);

    cl::Kernel kernel(program, "matrixMultiply");
    kernel.setArg(0, bufferA);
    kernel.setArg(1, bufferB);
    kernel.setArg(2, bufferC);
    kernel.setArg(3, N);

    cl::NDRange globalSize(N, N);
    queue.enqueueNDRangeKernel(kernel, cl::NullRange, globalSize);

    queue.enqueueReadBuffer(bufferC, CL_TRUE, 0, N * N * sizeof(int), &C[0][0]);
}

int main(int argc, char** argv) {
    int world_rank, world_size, N;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    if (world_rank == 0) {
        cout << "Enter the size of the matrices (N): ";
        cin >> N;
    }

    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);

    vector<vector<int>> A(N, vector<int>(N));
    vector<vector<int>> B(N, vector<int>(N));
    vector<vector<int>> C(N, vector<int>(N));

    if (world_rank == 0) {
        srand(static_cast<unsigned int>(time(0)));
        generateRandomMatrix(A, N);
        generateRandomMatrix(B, N);
    }

    for (int i = 0; i < N; i++) {
        MPI_Bcast(&B[i][0], N, MPI_INT, 0, MPI_COMM_WORLD);
    }

    int rows_per_process = N / world_size;
    int startRow = world_rank * rows_per_process;
    int endRow = (world_rank == world_size - 1) ? N : startRow + rows_per_process;

    MPI_Scatter(&A[0][0], rows_per_process * N, MPI_INT, &A[startRow][0], rows_per_process * N, MPI_INT, 0, MPI_COMM_WORLD);

    openCLMatrixMultiply(A, B, C, N, startRow, endRow);

    MPI_Gather(&C[startRow][0], rows_per_process * N, MPI_INT, &C[0][0], rows_per_process * N, MPI_INT, 0, MPI_COMM_WORLD);

    if (world_rank == 0) {
        ofstream outputFile("output.txt");
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                outputFile << C[i][j] << " ";
            }
            outputFile << endl;
        }
        outputFile.close();
        cout << "Matrix multiplication result written to output.txt" << endl;
    }

    MPI_Finalize();
    return 0;
}
