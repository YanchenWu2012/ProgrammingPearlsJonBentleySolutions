#include <iostream>
#include <iterator>
#include <random>
#include <set>
#include <vector>

std::vector<int> subset(int n, int m, std::mt19937_64& rng) {
    std::set<int> s;
    for (int i = 0; i < m; ++i) s.insert(i);

    for (int i = m; i < n; ++i) {
        std::uniform_int_distribution<int> dist(0, i);
        int j = dist(rng);
        if (j < m) {
            auto it = s.begin();
            std::advance(it, j);
            s.erase(it);
            s.insert(i);
        }
    }
    return std::vector<int>(s.begin(), s.end());
}

int main() {
    std::mt19937_64 rng(std::random_device{}());
    auto sub =subset(10, 4, rng);
    for (int x : sub) std::cout << x << ' ';
    std::cout << '\n';
}
