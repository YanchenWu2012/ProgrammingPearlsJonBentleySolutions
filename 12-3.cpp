#include <iostream>
#include <random>
#include <set>

long long testsUntilNotInSet(const std::set<int>& s, int n, std::mt19937& rng) {
    std::uniform_int_distribution<int> dist(0, n - 1);
    long long tests = 0;
    while (true) {
        int candidate = dist(rng);
        ++tests;
        if (s.find(candidate) == s.end()) {
            return tests;
        }
    }
}

int main() {
    int n = 100;
    int m = 40;
    std::mt19937 rng(42);

    std::set<int> s;
    std::uniform_int_distribution<int> dist(0, n - 1);
    while (static_cast<int>(s.size()) < m) {
        s.insert(dist(rng));
    }

    const int trials = 100000;
    long long totalTests = 0;
    for (int t = 0; t < trials; ++t) {
        totalTests += testsUntilNotInSet(s, n, rng);
    }

    std::cout << "Average member tests until finding element not in set: "
        << static_cast<double>(totalTests) / trials << "\n";
    return 0;
}
