#include <iostream>
#include <vector>
#include <unordered_map>
#include <chrono>
#include <random>

int unrolled_search(const std::vector<int>& data, int target) {
    const int n = static_cast<int>(data.size());
    int i = 0;

    for (; i <= n - 8; i += 8) {
        if (data[i] == target)     return i;
        if (data[i + 1] == target) return i + 1;
        if (data[i + 2] == target) return i + 2;
        if (data[i + 3] == target) return i + 3;
        if (data[i + 4] == target) return i + 4;
        if (data[i + 5] == target) return i + 5;
        if (data[i + 6] == target) return i + 6;
        if (data[i + 7] == target) return i + 7;
    }

    for (; i < n; ++i) {
        if (data[i] == target) return i;
    }
    return -1;
}

int main() {
    const int DATA_SIZE = 1000;
    const int NUM_QUERIES = 100000;

    std::vector<int> vec_data(DATA_SIZE);
    std::unordered_map<int, int> map_data;
    map_data.reserve(DATA_SIZE);

    for (int i = 0; i < DATA_SIZE; ++i) {
        int val = i * 7;
        vec_data[i] = val;
        map_data[val] = i;
    }

    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(0, DATA_SIZE * 8);
    std::vector<int> queries(NUM_QUERIES);
    for (int& q : queries) {
        q = dist(rng);
    }

    // stop compiler from optimizing away the loops
    volatile int sink = 0;

    auto start_unrolled = std::chrono::steady_clock::now();
    for (int q : queries) {
        sink = unrolled_search(vec_data, q);
    }
    auto end_unrolled = std::chrono::steady_clock::now();
    auto unrolled_us = std::chrono::duration_cast<std::chrono::microseconds>(
        end_unrolled - start_unrolled
    ).count();

    auto start_map = std::chrono::steady_clock::now();
    for (int q : queries) {
        auto it = map_data.find(q);
        sink = (it != map_data.end()) ? it->second : -1;
    }
    auto end_map = std::chrono::steady_clock::now();
    auto map_us = std::chrono::duration_cast<std::chrono::microseconds>(
        end_map - start_map
    ).count();

    std::cout << "100,000 Lookups across 1,000 integers:\n";
    std::cout << "Unrolled Linear Search: " << unrolled_us << " us\n";
    std::cout << "std::unordered_map:     " << map_us << " us\n";

    return 0;
}
