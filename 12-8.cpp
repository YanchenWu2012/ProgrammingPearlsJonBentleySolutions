#include <algorithm>
#include <iostream>
#include <random>
#include <vector>

std::vector<int> sample_distinct_random_order(int m, int n, std::mt19937_64& gen) {
    std::vector<int> pool(n);
    for (int i = 0; i < n; ++i) pool[i] = i;
    std::shuffle(pool.begin(), pool.end(), gen);
    pool.resize(m);
    return pool;
}

std::vector<int> sample_duplicates_sorted(int m, int n, std::mt19937_64& gen) {
    std::uniform_int_distribution<int> dist(0, n - 1);
    std::vector<int> out(m);
    for (int i = 0; i < m; ++i) out[i] = dist(gen);
    std::sort(out.begin(), out.end());
    return out;
}

std::vector<int> sample_duplicates_random_order(int m, int n, std::mt19937_64& gen) {
    std::uniform_int_distribution<int> dist(0, n - 1);
    std::vector<int> out(m);
    for (int i = 0; i < m; ++i) out[i] = dist(gen);
    return out;
}

int main() {
    std::mt19937_64 gen(42);
    auto print = [](const std::vector<int>& v) {
        for (int x : v) std::cout << x << ' ';
        std::cout << '\n';
        };

    std::cout << "Distinct, random order: ";
    print(sample_distinct_random_order(5, 10, gen));

    std::cout << "Duplicates, sorted:      ";
    print(sample_duplicates_sorted(5, 10, gen));

    std::cout << "Duplicates, random:      ";
    print(sample_duplicates_random_order(5, 10, gen));
    return 0;
}
