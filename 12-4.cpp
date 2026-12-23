#include <iostream>
#include <random>
#include <set>

long long runSetSampling(int m, int n, std::mt19937& rng) {
    std::set<int> chosen;
    std::uniform_int_distribution<int> dist(0, n - 1);
    long long memberTests = 0;

    while (static_cast<int>(chosen.size()) < m) {
        int x = dist(rng);
        ++memberTests;
        if (chosen.find(x) == chosen.end()) {
            chosen.insert(x);
        }
    }
    return memberTests;
}

double expectedMemberTests(int m, int n) {
    double sum = 0.0;
    for (int k = 0; k < m; ++k) {
        sum += static_cast<double>(n) / static_cast<double>(n - k);
    }
    return sum;
}

int main() {
    int m = 20, n = 50;
    std::mt19937 rng(42);
    const int trials = 50000;

    long long totalTests = 0;
    long long overMCount = 0;
    for (int t = 0; t < trials; ++t) {
        long long tests = runSetSampling(m, n, rng);
        totalTests += tests;
        if (tests > m) ++overMCount;
    }

    std::cout << "Simulated avg tests: " << static_cast<double>(totalTests) / trials << "\n";
    std::cout << "Theoretical E[tests]: " << expectedMemberTests(m, n) << "\n";
    std::cout << "Fraction with > m tests: " << static_cast<double>(overMCount) / trials << "\n";
    return 0;
}
