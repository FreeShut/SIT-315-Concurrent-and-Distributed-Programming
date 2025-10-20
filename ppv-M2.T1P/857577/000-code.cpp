#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <random>

using namespace std;
using namespace std::chrono;


void generateRandomMatrix(vector<vector<int>>& matrix, int N) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            matrix[i][j] = rand() % 10; 
        }
    }
}



void matrixMultiply(const vector<vector<int>>& A, const vector<vector<int>>& B, vector<vector<int>>& C, int N) {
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
    int N;

    cout << "Enter the size of the matrices (N): ";
    while (!(cin >> N) || N <= 0) {
        cout << "Invalid input. Please enter a positive integer for N: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    
    vector<vector<int>> A(N, vector<int>(N));
    vector<vector<int>> B(N, vector<int>(N));
    vector<vector<int>> C(N, vector<int>(N));

    
    srand(static_cast<unsigned int>(time(0)));

    
    generateRandomMatrix(A, N);
    generateRandomMatrix(B, N);

    auto start_time = high_resolution_clock::now();
    
    matrixMultiply(A, B, C, N);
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

    return 0;
}
