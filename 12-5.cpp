#include <chrono>
#include <iostream>
#include <random>
#include <unordered_set>
#include <vector>

using Clock = std::chrono::steady_clock;

std::vector<int> floydSubset(int m, int n, std::mt19937& rng) {
    std::unordered_set<int> s;
    s.reserve(m * 2);
    for (int j = n - m; j < n; ++j) {
        std::uniform_int_distribution<int> dist(0, j);
        int t = dist(rng);
        if (!s.insert(t).second) {
            s.insert(j);
        }
    }
    return std::vector<int>(s.begin(), s.end());
}

std::vector<int> setRejectionSubset(int m, int n, std::mt19937& rng) {
    std::unordered_set<int> s;
    s.reserve(m * 2);
    std::uniform_int_distribution<int> dist(0, n - 1);
    while (static_cast<int>(s.size()) < m) {
        s.insert(dist(rng));
    }
    return std::vector<int>(s.begin(), s.end());
}

std::vector<int> sequentialScanSubset(int m, int n, std::mt19937& rng) {
    std::vector<int> out;
    out.reserve(m);
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    int remNeeded = m;
    for (int i = 0; i < n && remNeeded > 0; ++i) {
        int remItems = n - i;
        if (dist(rng) < static_cast<double>(remNeeded) / remItems) {
            out.push_back(i);
            --remNeeded;
        }
    }
    return out;
}

template <typename Func>
double benchmarkMs(Func&& fn, int iterations) {
    auto start = Clock::now();
    volatile size_t sink = 0;
    for (int i = 0; i < iterations; ++i) {
        auto v = fn();
        sink += v.size();
    }
    auto end = Clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

int main() {
    int n = 100000;
    int m = 500;
    int iterations = 200;
    std::mt19937 rng(42);

    std::cout << "n=" << n << ", m=" << m << " (" << iterations << " runs)\n";
    std::cout << "Floyd:      " << benchmarkMs([&] { return floydSubset(m, n, rng); }, iterations) << " ms\n";
    std::cout << "SetReject:  " << benchmarkMs([&] { return setRejectionSubset(m, n, rng); }, iterations) << " ms\n";
    std::cout << "SeqScan:    " << benchmarkMs([&] { return sequentialScanSubset(m, n, rng); }, iterations) << " ms\n";
    return 0;
}
