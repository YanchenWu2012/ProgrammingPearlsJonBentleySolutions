#include <cstdlib>
#include <ctime>
#include <iostream>
#include <utility>
#include <vector>

static int partition(int x[], int n) {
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

void qsort(int x[], int n) {
    if (n <= 1) {
        return;
    }

    int p = partition(x, n);

    qsort(x, p);

    qsort(x + p + 1, n - p - 1);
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

    qsort(data.data(), n);

    std::cout << "After:  ";
    print_array(data.data(), n);

    return 0;
}
