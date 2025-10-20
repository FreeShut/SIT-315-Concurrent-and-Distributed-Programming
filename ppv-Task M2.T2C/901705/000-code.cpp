#include <iostream>
#include <vector>
#include <cmath>
#include <limits>
#include <ctime>
#include <chrono> 

using namespace std;

struct Point {
    double x;
    double y;
    int cluster;
    double minDist;

    Point() : x(0.0), y(0.0), cluster(-1), minDist(std::numeric_limits<double>::max()) {}
    Point(double x, double y) : x(x), y(y), cluster(-1), minDist(std::numeric_limits<double>::max()) {}
};

double distance(const Point& a, const Point& b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

void kmeans(vector<Point>& data, int K, int maxIters) {
    vector<Point> centroids(K);
    for (int i = 0; i < K; i++) {
        centroids[i] = data[i];
    }

    for (int iter = 0; iter < maxIters; iter++) {
        for (Point& p : data) {
            double minDist = std::numeric_limits<double>::max();
            for (int j = 0; j < K; j++) {
                double d = distance(p, centroids[j]);
                if (d < minDist) {
                    minDist = d;
                    p.cluster = j;
                    p.minDist = d;
                }
            }
        }
        vector<int> count(K, 0);
        vector<Point> sum(K);
        for (Point& p : data) {
            sum[p.cluster].x += p.x;
            sum[p.cluster].y += p.y;
            count[p.cluster]++;
        }

        for (int i = 0; i < K; i++) {
            if (count[i] != 0) {
                centroids[i].x = sum[i].x / count[i];
                centroids[i].y = sum[i].y / count[i];
            }
        }
    }
}

int main() {
    srand(time(0));
    int N = 1000;
    int K = 1;
    int maxIters = 100;

    vector<Point> data(N);
    for (int i = 0; i < N; i++) {
        data[i].x = rand() % 1000;
        data[i].y = rand() % 1000;
    }

    kmeans(data, K, maxIters);
    auto start = std::chrono::high_resolution_clock::now();

    kmeans(data, K, maxIters);
    cout << "K-means clustering completed for " << K << " clusters." << endl;

    // Timing mechanism: End time
    auto stop = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
    std::cout << "Time taken by function: " << duration.count() << " milliseconds" << endl;

    return 0;
}
