#include <iostream>
#include <cstdlib>
#include <time.h>
#include <chrono>
#include <omp.h>

using namespace std::chrono;
using namespace std;

void randomVector(int vector[], int size)
{
#pragma omp parallel for   
    for (int i = 0; i < size; i++)
    {
        
        vector[i] = rand() % 100;
    }
}

int main() {
    unsigned long size = 100000000;
    const int num_threads = 4;

    srand(time(0));

    int* v1, * v2, * v3;

    auto start = high_resolution_clock::now();

    v1 = (int*)malloc(size * sizeof(int));
    v2 = (int*)malloc(size * sizeof(int));
    v3 = (int*)malloc(size * sizeof(int));

    randomVector(v1, size);
    randomVector(v2, size);

#pragma omp parallel default(none) shared(v1, v2, v3, size) num_threads(num_threads)
    {
#pragma omp for
        for (int i = 0; i < size; i++) {
            v3[i] = v1[i] + v2[i];
        }
    }

    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(stop - start);

    std::cout << "Time taken by OpenMP implementation: "
        << duration.count() << " microseconds" << std::endl;

    return 0;
}

//1.2 
//int main() {
//    unsigned long size = 100000000;
//    const int num_threads = 4;
//
//    srand(time(0));
//
//    int* v1, * v2, * v3;
//
//    auto start = high_resolution_clock::now();
//
//    v1 = (int*)malloc(size * sizeof(int));
//    v2 = (int*)malloc(size * sizeof(int));
//    v3 = (int*)malloc(size * sizeof(int));
//
//    randomVector(v1, size);
//    randomVector(v2, size);
//
//    int total = 0;
//
//#pragma omp parallel for shared(v1, v2, v3, size) num_threads(num_threads)
//    for (int i = 0; i < size; i++) {
//        v3[i] = v1[i] + v2[i];
//#pragma omp atomic update
//        total += v3[i];
//    }
//
//    auto stop = high_resolution_clock::now();
//    auto duration = duration_cast<microseconds>(stop - start);
//
//    std::cout << "Time taken by OpenMP implementation: "
//        << duration.count() << " microseconds" << std::endl;
//
//    return 0;
//}
 


//1.3
//int main() {
//    unsigned long size = 100000000;
//    const int num_threads = 4;
//
//    srand(time(0));
//
//    int* v1, * v2, * v3;
//
//    auto start = high_resolution_clock::now();
//
//    v1 = (int*)malloc(size * sizeof(int));
//    v2 = (int*)malloc(size * sizeof(int));
//    v3 = (int*)malloc(size * sizeof(int));
//
//    randomVector(v1, size);
//    randomVector(v2, size);
//
//    int total = 0;
//
//#pragma omp parallel for shared(v1, v2, v3, size) reduction(+:total) num_threads(num_threads)
//    for (int i = 0; i < size; i++) {
//        v3[i] = v1[i] + v2[i];
//    }
//
//    auto stop = high_resolution_clock::now();
//    auto duration = duration_cast<microseconds>(stop - start);
//
//    std::cout << "Time taken by OpenMP implementation: "
//        << duration.count() << " microseconds" << std::endl;
//
//    return 0;
//}
//1.4
//int main() {
//    unsigned long size = 100000000;
//    const int num_threads = 4;
//
//    srand(time(0));
//
//    int* v1, * v2, * v3;
//
//    auto start = high_resolution_clock::now();
//
//    v1 = (int*)malloc(size * sizeof(int));
//    v2 = (int*)malloc(size * sizeof(int));
//    v3 = (int*)malloc(size * sizeof(int));
//
//    randomVector(v1, size);
//    randomVector(v2, size);
//
//    int total = 0;
//
//#pragma omp parallel for shared(v1, v2, v3, size) num_threads(num_threads)
//    for (int i = 0; i < size; i++) {
//        v3[i] = v1[i] + v2[i];
//#pragma omp critical
//        total += v3[i];
//    }
//
//    auto stop = high_resolution_clock::now();
//    auto duration = duration_cast<microseconds>(stop - start);
//
//    std::cout << "Time taken by OpenMP implementation: "
//        << duration.count() << " microseconds" << std::endl;
//
//    return 0;
//}
// 
//1.5
//int main() {
//    unsigned long size = 100000000;
//    const int num_threads = 4;
//    const int chunk_size = 1000; // Experiment with different chunk sizes
//
//    srand(time(0));
//
//    int* v1, * v2, * v3;
//
//    auto start = high_resolution_clock::now();
//
//    v1 = (int*)malloc(size * sizeof(int));
//    v2 = (int*)malloc(size * sizeof(int));
//    v3 = (int*)malloc(size * sizeof(int));
//
//    randomVector(v1, size);
//    randomVector(v2, size);
//
//    // Experiment with different scheduling techniques and chunk sizes
//#pragma omp parallel for shared(v1, v2, v3, size) schedule(static, chunk_size) num_threads(num_threads)
//    for (int i = 0; i < size; i++) {
//        v3[i] = v1[i] + v2[i];
//    }
//
//    auto stop = high_resolution_clock::now();
//    auto duration = duration_cast<microseconds>(stop - start);
//
//    std::cout << "Time taken by OpenMP implementation: "
//        << duration.count() << " microseconds" << std::endl;
//
//    return 0;
//}




