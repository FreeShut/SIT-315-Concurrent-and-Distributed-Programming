#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <random>
#include <mpi.h>
#include <omp.h>

using namespace std;
using namespace std::chrono;

void generateRandomMatrix(vector<vector<int>>& matrix, int N) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            matrix[i][j] = rand() % 10;
        }
    }
}

// Matrix multiplication using hybrid MPI and OpenMP
void mpi_omp_MatrixMultiply(const vector<vector<int>>& A, const vector<vector<int>>& B, vector<vector<int>>& C, int N) {
    int num_procs, rank;
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    // Calculate rows per process
    int rows_per_proc = N / num_procs;
    int remainder = N % num_procs;

    // Calculate the starting and ending row for this process
    int start_row = rank * rows_per_proc + min(rank, remainder);
    int end_row = start_row + rows_per_proc + (rank < remainder);

    for (int i = start_row; i < end_row; ++i) {
#pragma omp parallel for
        for (int j = 0; j < N; ++j) {
            C[i][j] = 0;
            for (int k = 0; k < N; ++k) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int num_procs, rank;
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    int N;
    cout << "Enter the size of the matrices (N): ";
    while (!(cin >> N) || N <= 0) {
        cout << "Invalid input. Please enter a positive integer for N: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\\n');
    }

    vector<vector<int>> A(N, vector<int>(N));
    vector<vector<int>> B(N, vector<int>(N));
    vector<vector<int>> C(N, vector<int>(N));

    srand(static_cast<unsigned int>(time(0)));
    generateRandomMatrix(A, N);
    generateRandomMatrix(B, N);

    auto start_time = high_resolution_clock::now();
    mpi_omp_MatrixMultiply(A, B, C, N);
    auto end_time = high_resolution_clock::now();

    auto duration = duration_cast<microseconds>(end_time - start_time);
    cout << "Matrix multiplication took " << duration.count() << " microseconds" << endl;

    ofstream outputFile("output.txt");
    if (outputFile.is_open()) {
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                outputFile << C[i][j] << " ";
            }
            outputFile << endl;
        }
        outputFile.close();
        cout << "Matrix multiplication result written to output.txt" << endl;
    }
    else {
        cout << "Unable to open output file." << endl;
    }

    MPI_Finalize();
    return 0;
}
