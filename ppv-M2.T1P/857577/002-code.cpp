#include <iostream>
#include <vector>
#include <pthread.h>
#include <chrono>

using namespace std;
using namespace std::chrono;

int N;
vector<vector<int>> A, B, C;

struct ThreadArgs {
    int startRow;
    int endRow;
};

void* parallelMatrix(void* args) {
    ThreadArgs* tArgs = (ThreadArgs*)args;
    for (int i = tArgs->startRow; i < tArgs->endRow; ++i) {
        for (int j = 0; j < N; ++j) {
            C[i][j] = 0;
            for (int k = 0; k < N; ++k) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return nullptr;
}

void* MatrixGeneration(void* args) {
    ThreadArgs* tArgs = (ThreadArgs*)args;
    for (int i = tArgs->startRow; i < tArgs->endRow; ++i) {
        for (int j = 0; j < N; ++j) {
            A[i][j] = rand() % 10;
            B[i][j] = rand() % 10;
        }
    }
    return nullptr;
}

int main() {
    cout << "Enter matrix size N: ";
    cin >> N;

    A = vector<vector<int>>(N, vector<int>(N, 0));
    B = vector<vector<int>>(N, vector<int>(N, 0));
    C = vector<vector<int>>(N, vector<int>(N, 0));

    vector<pthread_t> genThreads(2);
    vector<ThreadArgs> genTArgs(2);
    int rowsPerGenThread = N / 2;

    auto genStart = high_resolution_clock::now();

    for (int i = 0; i < 2; ++i) {
        genTArgs[i].startRow = i * rowsPerGenThread;
        genTArgs[i].endRow = (i == 1) ? N : genTArgs[i].startRow + rowsPerGenThread;
        pthread_create(&genThreads[i], nullptr, MatrixGeneration, &genTArgs[i]);
    }

    for (int i = 0; i < 2; ++i) {
        pthread_join(genThreads[i], nullptr);
    }

    auto genStop = high_resolution_clock::now();
    auto genDuration = duration_cast<microseconds>(genStop - genStart);
    cout << "Time taken for matrix generation with pthreads: " << genDuration.count() << " microseconds" << endl;

    for (int numThreads = 2; numThreads <= pthread_self(); ++numThreads) {
        vector<pthread_t> threads(numThreads);
        vector<ThreadArgs> tArgs(numThreads);

        int rowsPerThread = N / numThreads;

        auto start = high_resolution_clock::now();

        for (int i = 0; i < numThreads; ++i) {
            tArgs[i].startRow = i * rowsPerThread;
            tArgs[i].endRow = (i == numThreads - 1) ? N : tArgs[i].startRow + rowsPerThread;

            pthread_create(&threads[i], nullptr, parallelMatrix, &tArgs[i]);
        }

        for (int i = 0; i < numThreads; ++i) {
            pthread_join(threads[i], nullptr);
        }

        auto stop = high_resolution_clock::now();
        auto duration = duration_cast<microseconds>(stop - start);

        cout << "Time taken by function with " << numThreads << " threads: " << duration.count() << " microseconds" << endl;
    }

    return 0;
}
