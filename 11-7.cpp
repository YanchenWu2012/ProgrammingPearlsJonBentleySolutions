#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <cmath>

int* x;
std::mt19937 rng(42);

inline void swap_elems(int i, int j) {
    int temp = x[i];
    x[i] = x[j];
    x[j] = temp;
}

int randint(int l, int u) {
    std::uniform_int_distribution<int> dist(l, u);
    return dist(rng);
}

// 1. Simple Quicksort
void qsort1(int l, int u) {
    if (l >= u) return;
    int m = l;
    for (int i = l + 1; i <= u; i++) {
        if (x[i] < x[l]) {
            swap_elems(++m, i);
        }
    }
    swap_elems(l, m);
    qsort1(l, m - 1);
    qsort1(m + 1, u);
}

// 2. Two-sided partitioning 
void qsort2(int l, int u) {
    if (l >= u) return;
    int t = x[l];
    int i = l;
    int j = u + 1;
    for (;;) {
        do i++; while (i <= u && x[i] < t);
        do j--; while (x[j] > t);
        if (i > j) break;
        swap_elems(i, j);
    }
    swap_elems(l, j);
    qsort2(l, j - 1);
    qsort2(j + 1, u);
}

// 3. Two-sided partitioning + random pivot 
void qsort3_rand(int l, int u) {
    if (l >= u) return;
    swap_elems(l, randint(l, u));
    int t = x[l];
    int i = l;
    int j = u + 1;
    for (;;) {
        do i++; while (i <= u && x[i] < t);
        do j--; while (x[j] > t);
        if (i > j) break;
        swap_elems(i, j);
    }
    swap_elems(l, j);
    qsort3_rand(l, j - 1);
    qsort3_rand(j + 1, u);
}

// 4. Cutoff + random pivot + inlined inner swap + insertion sort cleanup 
const int CUTOFF = 50;

void qsort4(int l, int u) {
    if (u - l < CUTOFF) return;
    swap_elems(l, randint(l, u));
    int t = x[l];
    int i = l;
    int j = u + 1;
    for (;;) {
        do i++; while (i <= u && x[i] < t);
        do j--; while (x[j] > t);
        if (i > j) break;
        int temp = x[i];
        x[i] = x[j];
        x[j] = temp;
    }
    swap_elems(l, j);
    qsort4(l, j - 1);
    qsort4(j + 1, u);
}

void isort3(int n) {
    for (int i = 1; i < n; i++) {
        int t = x[i];
        int j = i;
        for (; j > 0 && x[j - 1] > t; j--) {
            x[j] = x[j - 1];
        }
        x[j] = t;
    }
}

void sort4_combined(int n) {
    qsort4(0, n - 1);
    isort3(n);
}

// 5. C library qsort 
int cmp_ints(const void* a, const void* b) {
    int arg1 = *static_cast<const int*>(a);
    int arg2 = *static_cast<const int*>(b);
    return (arg1 > arg2) - (arg1 < arg2);
}

void c_library_qsort(int n) {
    std::qsort(x, n, sizeof(int), cmp_ints);
}

// 6. C++ library std::sort 
void cpp_library_sort(int n) {
    std::sort(x, x + n);
}

template <typename Func>
long long benchmark(Func sort_fn, const std::vector<int>& original) {
    std::vector<int> arr = original;
    x = arr.data();

    auto start = std::chrono::high_resolution_clock::now();
    sort_fn(static_cast<int>(arr.size()));
    auto end = std::chrono::high_resolution_clock::now();

    if (!std::is_sorted(arr.begin(), arr.end())) {
        std::cerr << "Error: Array was not sorted properly!\n";
    }

    return std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
}

int main() {
    std::vector<int> powers = { 3, 4, 5, 6 };

    std::cout << std::left
        << std::setw(12) << "Size (10^p)"
        << std::setw(16) << "1. Simple"
        << std::setw(16) << "2. 2-Sided"
        << std::setw(16) << "3. 2-Sid+Rand"
        << std::setw(16) << "4. qsort4+ins"
        << std::setw(16) << "5. C qsort"
        << std::setw(16) << "6. C++ sort"
        << "\n" << std::string(108, '-') << "\n";

    for (int p : powers) {
        int n = static_cast<int>(std::pow(10, p));
        std::vector<int> data(n);
        std::uniform_int_distribution<int> val_dist(0, 1000000000);
        for (int i = 0; i < n; i++) {
            data[i] = val_dist(rng);
        }

        long long t1 = benchmark([](int sz) { qsort1(0, sz - 1); }, data);
        long long t2 = benchmark([](int sz) { qsort2(0, sz - 1); }, data);
        long long t3 = benchmark([](int sz) { qsort3_rand(0, sz - 1); }, data);
        long long t4 = benchmark([](int sz) { sort4_combined(sz); }, data);
        long long t5 = benchmark([](int sz) { c_library_qsort(sz); }, data);
        long long t6 = benchmark([](int sz) { cpp_library_sort(sz); }, data);

        std::cout << std::left
            << std::setw(12) << ("10^" + std::to_string(p))
            << std::setw(16) << t1
            << std::setw(16) << t2
            << std::setw(16) << t3
            << std::setw(16) << t4
            << std::setw(16) << t5
            << std::setw(16) << t6
            << " (ns)\n";
    }

    return 0;
}
