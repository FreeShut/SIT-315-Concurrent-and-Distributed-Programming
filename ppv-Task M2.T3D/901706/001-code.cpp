#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <map>
#include <set>


struct TrafficData {
    std::string timestamp;
    int traffic_light_id;
    int num_cars;

    bool operator<(const TrafficData& other) const {
        return num_cars < other.num_cars;
    }
};


class BoundedBuffer {
private:
    std::queue<TrafficData> buffer;
    std::mutex mtx;
    std::condition_variable cv;
    int max_size;

public:
    BoundedBuffer(int size) : max_size(size) {}

    void add(TrafficData data) {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [this]() { return buffer.size() < max_size; });
        buffer.push(data);
        cv.notify_all();
    }

    TrafficData remove() {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [this]() { return !buffer.empty(); });
        TrafficData data = buffer.front();
        buffer.pop();
        cv.notify_all();
        return data;
    }
};

class TopTrafficLights {
private:
    int N;
    std::map<int, int> lightCounts; 
    std::multiset<TrafficData> topN; 

public:

    TopTrafficLights(int n) : N(n) {}

    void update(const TrafficData& data) {
        if (lightCounts.find(data.traffic_light_id) == lightCounts.end()) {
            lightCounts[data.traffic_light_id] = 0;
        }
        auto it = topN.find(TrafficData{ "", data.traffic_light_id, lightCounts[data.traffic_light_id] });
        if (it != topN.end()) {
            topN.erase(it);
        }
        lightCounts[data.traffic_light_id] += data.num_cars;

        TrafficData newData = data;
        newData.num_cars = lightCounts[data.traffic_light_id];
        topN.insert(newData);

        while (topN.size() > N) {
            topN.erase(topN.begin()); 
        }
    }

    void printTopN() {
        std::cout << "Top " << N << " congested traffic lights:" << std::endl;
        for (auto it = topN.rbegin(); it != topN.rend(); ++it) {
            std::cout << "Traffic Light ID: " << it->traffic_light_id << ", Cars: " << it->num_cars << std::endl;
        }
    }
};

const TrafficData SENTINEL = { "", -1, -1 };

void producer(BoundedBuffer& buffer, const std::string& filename) {
    std::ifstream file(filename);
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        TrafficData data;
        std::getline(ss, data.timestamp, ',');
        ss >> data.traffic_light_id;
        ss.ignore(); 
        ss >> data.num_cars;
        buffer.add(data);
    }
    file.close();
}
void consumer(BoundedBuffer& buffer, TopTrafficLights& topLights) {
    while (true) {
        TrafficData data = buffer.remove();
        if (data.traffic_light_id == SENTINEL.traffic_light_id) {
            break;
        }
        topLights.update(data);
    }
}
int main() {
    const std::string filename = "traffic_data.txt"; 
    const int numProducers = 2;
    const int numConsumers = 2;
    const int bufferSize = 100;
    const int topN = 5;

    BoundedBuffer buffer(bufferSize);
    TopTrafficLights topLights(topN);

    std::vector<std::thread> producers;
    std::vector<std::thread> consumers;


    for (int i = 0; i < numProducers; i++) {
        producers.push_back(std::thread(producer, std::ref(buffer), filename));
    }

    for (int i = 0; i < numConsumers; i++) {
        consumers.push_back(std::thread(consumer, std::ref(buffer), std::ref(topLights)));
    }

    for (auto& t : producers) {
        t.join();
    }
    for (int i = 0; i < numConsumers; i++) {
        buffer.add(SENTINEL);
    } 

    for (auto& t : consumers) {
        t.join();
    }
    topLights.printTopN();

    return 0;
}
