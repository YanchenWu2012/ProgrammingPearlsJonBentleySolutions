#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>

int sequentialSearch(const std::vector<int>& arr, int target) {
    for (size_t i = 0; i < arr.size(); ++i) {
        if (arr[i] == target) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int binarySearch(const std::vector<int>& arr, int target) {
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) {
            return mid;
        }
        else if (arr[mid] < target) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    std::vector<int> sizes = { 10, 50, 100, 500, 1000, 5000, 10000, 50000, 100000, 500000, 1000000 };
    int numIterations = 5000;

    std::cout << "Array Size\tSequential (us)\tBinary (us)\n";
    std::cout << "--------------------------------------------\n";

    bool crossoverFound = false;

    for (int n : sizes) {
        std::vector<int> arr(n);
        for (int i = 0; i < n; ++i) {
            arr[i] = i * 2;
        }

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, (n - 1) * 2);

        std::vector<int> targets(numIterations);
        for (int i = 0; i < numIterations; ++i) {
            targets[i] = dis(gen);
        }

        auto startSeq = std::chrono::high_resolution_clock::now();
        for (int iter = 0; iter < numIterations; ++iter) {
            volatile int result = sequentialSearch(arr, targets[iter]);
            (void)result; 
        }
        auto endSeq = std::chrono::high_resolution_clock::now();
        auto durationSeq = std::chrono::duration_cast<std::chrono::microseconds>(endSeq - startSeq).count();

        auto startBin = std::chrono::high_resolution_clock::now();
        for (int iter = 0; iter < numIterations; ++iter) {
            volatile int result = binarySearch(arr, targets[iter]);
            (void)result;
        }
        auto endBin = std::chrono::high_resolution_clock::now();
        auto durationBin = std::chrono::duration_cast<std::chrono::microseconds>(endBin - startBin).count();

        std::cout << n << "\t\t" << durationSeq << "\t\t" << durationBin << "\n";

        if (!crossoverFound && durationBin < durationSeq) {
            std::cout << "==> Crossover point detected around N = " << n << "\n\n";
            crossoverFound = true;
        }
    }

    return 0;
}
