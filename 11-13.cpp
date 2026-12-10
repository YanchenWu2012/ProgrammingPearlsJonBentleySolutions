#include <cstdlib>
#include <ctime>
#include <iostream>
#include <utility>
#include <vector>

static int median_of_three_index(const int x[], int n) {
    if (n <= 2) {
        return 0;
    }

    int i1 = std::rand() % n;
    int i2 = std::rand() % n;
    int i3 = std::rand() % n;

    int a = x[i1], b = x[i2], c = x[i3];

    if ((a <= b && b <= c) || (c <= b && b <= a)) return i2;
    if ((b <= a && a <= c) || (c <= a && a <= b)) return i1;
    return i3;
}

static int partition_median_of_three(int x[], int n) {
    int pivot_idx = median_of_three_index(x, n);
    std::swap(x[0], x[pivot_idx]);

    int pivot = x[0];
    int i = 0;

    for (int j = 1; j < n; ++j) {
        if (x[j] < pivot) {
            ++i;
            std::swap(x[i], x[j]);
        }
    }
    std::swap(x[0], x[i]);
    return i;
}

static void quicksort(int x[], int n) {
    if (n <= 1) {
        return;
    }

    int pivot_pos = partition_median_of_three(x, n);

    quicksort(x, pivot_pos);

    quicksort(x + pivot_pos + 1, n - pivot_pos - 1);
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
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    std::vector<int> data = { 38, 27, 43, 3, 9, 82, 10, 27, -5, 0, 100, 14 };
    int n = static_cast<int>(data.size());

    std::cout << "Before: ";
    print_array(data.data(), n);

    quicksort(data.data(), n);

    std::cout << "After:  ";
    print_array(data.data(), n);

    return 0;
}
