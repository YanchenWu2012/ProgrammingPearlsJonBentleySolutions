#include <iostream>
#include <random>
#include <unordered_set>
#include <vector>

std::vector<int> floyd_sample(int m, int n, std::mt19937_64& gen) {
    std::unordered_set<int> chosen;
    chosen.reserve(static_cast<size_t>(m) * 2);

    for (int j = n - m; j < n; ++j) {
        std::uniform_int_distribution<int> dist(0, j);
        int t = dist(gen);
        if (!chosen.insert(t).second) {
            chosen.insert(j);
        }
    }
    return std::vector<int>(chosen.begin(), chosen.end());
}

int main() {
    std::mt19937_64 gen(std::random_device{}());
    auto sample = floyd_sample(8, 10, gen);
    for (int x : sample) std::cout << x << ' ';
    std::cout << '\n';
    return 0;
}
