#include <iostream>
#include <string>
#include <utility>
#include <vector>


int lomuto_bit_partition(std::vector<std::string>& arr, int left, int right, int depth) {
    char pivot_bit = arr[right][depth];
    int i = left - 1;

    for (int j = left; j < right; ++j) {
        if (arr[j][depth] == '0') {
            ++i;
            std::swap(arr[i], arr[j]);
        }
    }

    ++i;
    std::swap(arr[i], arr[right]);

    return (pivot_bit == '0') ? i : (i - 1);
}

void lomuto_bit_sort(std::vector<std::string>& arr, int lo, int hi, int depth = 0) {
    if (lo >= hi) {
        return;
    }

    int p = lo;
    for (int idx = lo; idx <= hi; ++idx) {
        if (static_cast<int>(arr[idx].size()) <= depth) {
            std::swap(arr[p], arr[idx]);
            ++p;
        }
    }

    if (p > hi) {
        return;
    }

    int last_zero = lomuto_bit_partition(arr, p, hi, depth);

    if (p <= last_zero) {
        lomuto_bit_sort(arr, p, last_zero, depth + 1);
    }
    if (last_zero + 1 <= hi) {
        lomuto_bit_sort(arr, last_zero + 1, hi, depth + 1);
    }
}

int main() {
    std::vector<std::string> bits = {
        "1011",
        "10",
        "0",
        "101",
        "0110",
        "",
        "01",
        "110"
    };

    lomuto_bit_sort(bits, 0, static_cast<int>(bits.size()) - 1, 0);

    for (const auto& s : bits) {
        std::cout << (s.empty() ? "<empty>" : s) << '\n';
    }
    return 0;
}
