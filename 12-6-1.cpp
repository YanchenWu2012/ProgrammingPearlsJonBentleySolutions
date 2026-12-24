#include <iostream>
#include <numeric>
#include <random>
#include <vector>

std::vector<int> subset(int n, int m, std::mt19937& rng) {
    std::vector<int> a(n);
    std::iota(a.begin(), a.end(), 0);
    for (int i = 0; i < m; ++i) {
        std::uniform_int_distribution<int> dist(i, n - 1);
        std::swap(a[i], a[dist(rng)]);
    }
    a.resize(m);
    return a;
}

int main() {
    std::mt19937 rng(std::random_device{}());
    auto sub = subset(400, 20, rng);
    for (int x : sub) std::cout << x << ' ';
    std::cout << '\n';
}
