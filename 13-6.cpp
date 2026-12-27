#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <vector>

class BitVectorSet {
    int maxval;
    std::vector<uint64_t> bits;

public:
    BitVectorSet(int /*m*/, int n)
        : maxval(n), bits((static_cast<size_t>(n) + 63) / 64, 0ULL) {
    }

    void insert(int t) {
        if (0 <= t && t < maxval) {
            bits[static_cast<size_t>(t) >> 6] |= (1ULL << (t & 63));
        }
    }
};

class ArrayIntSet {
    std::vector<int> data;

public:
    ArrayIntSet(int m, int /*n*/) { data.reserve(static_cast<size_t>(m)); }

    void insert(int t) {
        size_t i = 0;
        while (i < data.size() && data[i] < t) ++i;
        if (i < data.size() && data[i] == t) return;
        data.insert(data.begin() + static_cast<long>(i), t);
    }
};

class ListIntSet {
    struct Node {
        int val;
        Node* next;
        Node(int v, Node* n) : val(v), next(n) {}
    };

    std::vector<Node> pool;
    size_t next_free = 0;
    Node* head = nullptr;

public:
    ListIntSet(int m, int /*n*/) : pool() { pool.reserve(static_cast<size_t>(m)); }

    void insert(int t) {
        Node** pp = &head;
        while (*pp != nullptr && (*pp)->val < t) {
            pp = &((*pp)->next);
        }
        if (*pp != nullptr && (*pp)->val == t) return;
        pool.emplace_back(t, *pp);
        *pp = &pool.back();
    }
};

class BinsIntSet {
    struct Node {
        int val;
        Node* next;
        Node(int v, Node* n) : val(v), next(n) {}
    };

    int maxval;
    int num_bins;
    std::vector<Node> pool;
    std::vector<Node*> bins;

public:
    BinsIntSet(int m, int n, int n_bins = 64)
        : maxval(n > 0 ? n : 1),
        num_bins(n_bins > 0 ? n_bins : 1),
        bins(static_cast<size_t>(n_bins > 0 ? n_bins : 1), nullptr) {
        pool.reserve(static_cast<size_t>(m));
    }

    void insert(int t) {
        int idx = static_cast<int>((static_cast<long long>(t) * num_bins) / maxval);
        if (idx < 0) idx = 0;
        if (idx >= num_bins) idx = num_bins - 1;

        Node** pp = &bins[static_cast<size_t>(idx)];
        while (*pp != nullptr && (*pp)->val < t) {
            pp = &((*pp)->next);
        }
        if (*pp != nullptr && (*pp)->val == t) return;
        pool.emplace_back(t, *pp);
        *pp = &pool.back();
    }
};

class BSTIntSet {
    struct Node {
        int val;
        Node* left = nullptr;
        Node* right = nullptr;
        explicit Node(int v) : val(v) {}
    };

    std::vector<Node> pool;
    Node* root = nullptr;

public:
    BSTIntSet(int m, int /*n*/) { pool.reserve(static_cast<size_t>(m)); }

    void insert(int t) {
        Node** pp = &root;
        while (*pp != nullptr && (*pp)->val != t) {
            pp = (t < (*pp)->val) ? &((*pp)->left) : &((*pp)->right);
        }
        if (*pp != nullptr) return;
        pool.emplace_back(t);
        *pp = &pool.back();
    }
};

template <typename IntSetImp>
double time_sequential_insert(int m, int n) {
    using clock = std::chrono::steady_clock;
    auto start = clock::now();

    IntSetImp S(m, n);
    for (int i = 0; i < m; i++) {
        S.insert(i);
    }

    auto end = clock::now();
    std::chrono::duration<double, std::milli> ms = end - start;
    return ms.count();
}

int main() {
    const int m = 10000;
    const int n = 10000;

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Timing sequential insert for m = " << m << ", n = " << n << "\n\n";

    std::cout << "BitVectorSet : " << time_sequential_insert<BitVectorSet>(m, n) << " ms\n";
    std::cout << "BinsIntSet   : " << time_sequential_insert<BinsIntSet>(m, n) << " ms\n";
    std::cout << "ArrayIntSet  : " << time_sequential_insert<ArrayIntSet>(m, n) << " ms\n";
    std::cout << "ListIntSet   : " << time_sequential_insert<ListIntSet>(m, n) << " ms\n";
    std::cout << "BSTIntSet    : " << time_sequential_insert<BSTIntSet>(m, n) << " ms\n";

    return 0;
}
