#include <iostream>
#include <random>
#include <vector>

namespace {
    std::mt19937_64& rng() {
        static std::mt19937_64 gen(std::random_device{}());
        return gen;
    }

    bool rand_less(int n, int m) {
        std::uniform_int_distribution<int> dist(0, n - 1);
        return dist(rng()) < m;
    }
}

void randselect_increasing(int m, int n) {
    if (m <= 0 || m > n) return;
    if (rand_less(n, m)) {
        randselect_increasing(m - 1, n - 1);
        std::cout << (n - 1) << ' ';
    }
    else {
        randselect_increasing(m, n - 1);
    }
}

void all_subsets(int m, int n, std::vector<int>& current) {
    if (m == 0) {
        for (size_t i = 0; i < current.size(); ++i) {
            std::cout << current[i] << (i + 1 < current.size() ? ' ' : '\n');
        }
        return;
    }
    if (n < m) return;

    current.push_back(n - 1);
    all_subsets(m - 1, n - 1, current);
    current.pop_back();

    all_subsets(m, n - 1, current);
}

int main() {
    std::cout << "7a (increasing sample): ";
    randselect_increasing(4, 10);
    std::cout << "\n7b (all 2-subsets of 0..3):\n";
    std::vector<int> cur;
    all_subsets(2, 4, cur);
    return 0;
}
