#include <iostream>
#include <vector>
#include <algorithm>

int small(const std::vector<int>& x, int k) {
    if (x.empty() || k <= 0) {
        return -1;
    }

    int max_val = *std::max_element(x.begin(), x.end());
    if (max_val < 0) {
        return -1;
    }

    std::vector<int> count(static_cast<size_t>(max_val) + 1, 0);
    for (int val : x) {
        count[val]++;
    }

    int distinct_seen = 0;
    for (int i = 0; i < static_cast<int>(count.size()); ++i) {
        if (count[i] > 0) {
            ++distinct_seen;
            if (distinct_seen == k) {
                return i;
            }
        }
    }

    return -1;
}

static void print_array(const int x[], int n) {
    std::cout << "[";
    for (int i = 0; i < n; ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << x[i];
    }
    std::cout << "]\n";
}

int main() {
    std::vector<int> data = { 38, 27, 43, 3, 9, 82, 10, 27, 12, 0, 100, 14 };
    int k = 3;
    std::cout << "data = { 38, 27, 43, 3, 9, 82, 10, 27, 12, 0, 100, 14 } | K = " << k
        << "\nResult: " << small(data, k) << "\n";
    return 0;
}
