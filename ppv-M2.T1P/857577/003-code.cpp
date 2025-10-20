#include <iostream>
#include <vector>
#include <chrono>
#include <omp.h>

using namespace std;
using namespace std::chrono;

int N;
vector<vector<int>> A, B, C;

void matrixMultiply() {
#pragma omp parallel for
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            C[i][j] = 0;
            for (int k = 0; k < N; ++k) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

int main() {
    cout << "Enter matrix size N: ";
    cin >> N;

    A = vector<vector<int>>(N, vector<int>(N));
    B = vector<vector<int>>(N, vector<int>(N));
    C = vector<vector<int>>(N, vector<int>(N, 0));

    auto genStart = high_resolution_clock::now();

#pragma omp parallel for
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            A[i][j] = rand() % 10;
            B[i][j] = rand() % 10;
        }
    }

    auto genStop = high_resolution_clock::now();
    auto genDuration = duration_cast<microseconds>(genStop - genStart);
    cout << "Time taken for matrix generation with OpenMP: " << genDuration.count() << " microseconds" << endl;

    auto start = high_resolution_clock::now();
    matrixMultiply();
    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(stop - start);

    cout << "Time taken by OpenMP version: " << duration.count() << " microseconds" << endl;

    return 0;
}
