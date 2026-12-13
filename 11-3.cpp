#include <algorithm>
#include <chrono>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

void insertion_sort(std::vector<int>& x, int l, int u) {
    for (int i = l + 1; i <= u; ++i) {
        int key = x[i];
        int j = i - 1;
        while (j >= l && x[j] > key) {
            x[j + 1] = x[j];
            --j;
        }
        x[j + 1] = key;
    }
}

void qs(std::vector<int>& x, int l, int u, int c) {
    if (u - l < c) {
        return;
    }

    int t = x[l];
    int i = l;
    int j = u + 1;

    while (true) {
        do {
            ++i;
        } while (i <= u && x[i] < t);

        do {
            --j;
        } while (j > l && x[j] > t);

        if (i > j) {
            break;
        }
        std::swap(x[i], x[j]);
    }
    std::swap(x[l], x[j]);

    qs(x, l, j - 1, c);
    qs(x, j + 1, u, c);
}

int main() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(1, 100);

    std::vector<int> base_arr(500000);
    for (int& val : base_arr) {
        val = dist(gen);
    }

    std::vector<int> x;
    std::vector<int> y;

    for (int cutoff = 0; cutoff < 501; cutoff += 2) {
        std::vector<int> arr = base_arr;
        x.push_back(cutoff);

        auto start = std::chrono::steady_clock::now();
        qs(arr, 0, static_cast<int>(arr.size()) - 1, cutoff);
        if (cutoff > 0) {
            insertion_sort(arr, 0, static_cast<int>(arr.size()) - 1);
        }
        auto end = std::chrono::steady_clock::now();

        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        std::cout << "Time: " << elapsed.count() << " ms with cutoff " << cutoff
            << " , sorted?" << (std::is_sorted(arr.begin(), arr.end()) ? "Yes" : "No")
            << "\n";
        y.push_back(static_cast<int>(10 * elapsed.count()));
    }

    std::cout << "a = [";
    for (int i : x) {
        std::cout << i << ", ";
    }
    std::cout << "]\n";

    std::cout << "b = [";
    for (int i : y) {
        std::cout << i << ", ";
    }
    std::cout << "]\n";

    return 0;
}
