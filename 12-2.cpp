#include <iostream>
#include <random>
#include <stdexcept>
#include <vector>

std::vector<int> biased_subset(int n, int m, std::mt19937& rng) {
    if (n <= 0 || m < 0 || m > n) {
        throw std::invalid_argument("Require 0 <= m <= n and n > 0.");
    }

    std::vector<int> subset;
    if (m == 0) {
        return subset;
    }

    std::uniform_int_distribution<int> dist(0, n - 1);
    int start = dist(rng);

    subset.reserve(m);
    for (int i = 0; i < m; ++i) {
        subset.push_back((start + i) % n);
    }
    return subset;
}

int main() {
    int n = 4;
    int m = 2;
    std::random_device rd;
    std::mt19937 rng(rd());

    std::vector<int> counts(n, 0);
    const int trials = 100000;

    for (int t = 0; t < trials; ++t) {
        std::vector<int> s = biased_subset(n, m, rng);
        for (int x : s) {
            ++counts[x];
        }
    }

    for (int x = 0; x < n; ++x) {
        double empirical_prob = static_cast<double>(counts[x]) / trials;
        double expected_prob = static_cast<double>(m) / n;
        std::cout << "Element " << x
            << ": empirical = " << empirical_prob
            << ", expected (m/n) = " << expected_prob << '\n';
    }

    return 0;
}
