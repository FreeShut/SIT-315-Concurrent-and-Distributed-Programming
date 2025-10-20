#include <iostream>
#include <cstdlib>
#include <time.h>
#include <chrono>
#include <thread>

using namespace std::chrono;
using namespace std;

void randomVectorSegment(int* vec, int start, int end) {
    for (int i = start; i < end; i++) {
        vec[i] = rand() % 100;
    }
}

void parallelAddition(int* v1, int* v2, int* v3, int start, int end) {
    for (int i = start; i < end; i++) {
        v3[i] = v1[i] + v2[i];
    }
}

int main() {
    unsigned long size = 100000000;
    const int num_threads = 4;

    int* v1 = new int[size];
    int* v2 = new int[size];
    int* v3 = new int[size];

    srand(time(nullptr));

    auto start = high_resolution_clock::now();

    std::thread randThreads[num_threads];
    int chunk_size = size / num_threads;
    for (int i = 0; i < num_threads; i++) {
        int start_index = i * chunk_size;
        int end_index = (i == num_threads - 1) ? size : (i + 1) * chunk_size;
        randThreads[i] = std::thread(randomVectorSegment, v1, start_index, end_index);
    }
    for (int i = 0; i < num_threads; i++) {
        randThreads[i].join();
    }
    for (int i = 0; i < num_threads; i++) {
        int start_index = i * chunk_size;
        int end_index = (i == num_threads - 1) ? size : (i + 1) * chunk_size;
        randThreads[i] = std::thread(randomVectorSegment, v2, start_index, end_index);
    }
    for (int i = 0; i < num_threads; i++) {
        randThreads[i].join();
    }

    std::thread addThreads[num_threads];
    for (int i = 0; i < num_threads; i++) {
        int start_index = i * chunk_size;
        int end_index = (i == num_threads - 1) ? size : (i + 1) * chunk_size;
        addThreads[i] = std::thread(parallelAddition, v1, v2, v3, start_index, end_index);
    }
    for (int i = 0; i < num_threads; i++) {
        addThreads[i].join();
    }

    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(stop - start);

    cout << "Time taken: " << duration.count() << " ms" << endl;

    delete[] v1;
    delete[] v2;
    delete[] v3;

    return 0;
}
