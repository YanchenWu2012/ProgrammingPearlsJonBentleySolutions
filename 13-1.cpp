#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <stdexcept>
#include <unordered_set>
#include <vector>

// Generates a uniform random non-negative integer using a 64-bit engine
int bigrand() {
    static std::mt19937_64 rng(std::random_device{}());
    static std::uniform_int_distribution<long long> dist(0, RAND_MAX);
    return static_cast<int>(dist(rng));
}

class IntSetImp {
public:
    IntSetImp(int max_elements, int upper_bound) {
        elements_.reserve(static_cast<size_t>(max_elements));
    }

    int size() const {
        return static_cast<int>(elements_.size());
    }

    void insert(int val) {
        elements_.insert(val);
    }

    void report(int* out) const {
        int idx = 0;
        for (int val : elements_) {
            out[idx++] = val;
        }
        std::sort(out, out + idx);
    }

private:
    std::unordered_set<int> elements_;
};

void genfloyd(int m, int n, int* out) {
    if (m < 0 || n <= 0 || m > n) {
        throw std::invalid_argument("Require 0 <= m <= n and n > 0");
    }

    IntSetImp S(m, n);
    for (int j = n - m; j < n; j++) {
        int t = bigrand() % (j + 1);
        int oldsize = S.size();
        S.insert(t);
        if (S.size() == oldsize) { // t was already in S
            S.insert(j);
        }
    }
    S.report(out);
}

int main() {
    int m = 5;   // sample size
    int n = 20;  // range [0, n - 1]
    std::vector<int> sample(m);

    genfloyd(m, n, sample.data());

    std::cout << "Sample of " << m << " from [0, " << n - 1 << "]: ";
    for (int x : sample) {
        std::cout << x << ' ';
    }
    std::cout << '\n';

    return 0;
}
