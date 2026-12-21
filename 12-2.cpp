#include <iostream>
#include <random>
#include <vector>

std::vector<int> chooseIndependent(int m, int n, std::mt19937& rng) {
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    double prob = static_cast<double>(m) / static_cast<double>(n);
    std::vector<int> result;

    for (int i = 0; i < n; ++i) {
        if (dist(rng) < prob) {
            result.push_back(i);
        }
    }
    return result;
}

int main() {
    int m = 3, n = 10;
    std::mt19937 rng(42);
    auto subset = chooseIndependent(m, n, rng);

    for (int x : subset) std::cout << x << " ";
    std::cout << "\n";
    return 0;
}
//an empty subset can be chosen with probability (1 - m/n)^n
//m-element subset has probability (m/n)^m (1 - m/n)^{n-m})
