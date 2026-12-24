#include <iostream>
#include <random>
#include <unordered_set>
#include <vector>

void mergesort(std::vector<int>& a, std::vector<int>& tmp, int left, int right) {
    if (right - left <= 1) return;
    int mid = left + (right - left) / 2;
    mergesort(a, tmp, left, mid);
    mergesort(a, tmp, mid, right);

    int i = left, j = mid, k = left;
    while (i < mid && j < right) {
        if (a[i] <= a[j]) tmp[k++] = a[i++];
        else tmp[k++] = a[j++];
    }
    while (i < mid) tmp[k++] = a[i++];
    while (j < right) tmp[k++] = a[j++];
    for (int idx = left; idx < right; ++idx) a[idx] = tmp[idx];
}

std::vector<int> random_sorted_subset_fast(int n, int m, std::mt19937_64& rng) {
    std::unordered_set<int> chosen;
    chosen.reserve(m * 2);

    for (int i = n - m; i < n; ++i) {
        std::uniform_int_distribution<int> dist(0, i);
        int t = dist(rng);
        if (!chosen.insert(t).second) {
            chosen.insert(i);
        }
    }

    std::vector<int> result(chosen.begin(), chosen.end());
    std::vector<int> tmp(result.size());


    mergesort(result, tmp, 0, static_cast<int>(result.size()));
    return result;
}

int main() {
    std::mt19937_64 rng(std::random_device{}());
    auto sub = random_sorted_subset_fast(1000000000, 6, rng);
    for (int x : sub) std::cout << x << ' ';
    std::cout << '\n';
}
