#include <cstdlib>
#include <ctime>
#include <iostream>
#include <utility>

void fat_partition(int x[], int l, int u, int t, int& out_a, int& out_b) {
    int a = l;
    int b = l;
    int c = u;

    while (b <= c) {
        if (x[b] < t) {
            std::swap(x[a], x[b]);
            a++;
            b++;
        }
        else if (x[b] > t) {
            std::swap(x[b], x[c]);
            c--;
        }
        else {
            b++;
        }
    }

    out_a = a;
    out_b = c;
}

void quicksort(int x[], int l, int u) {
    if (l >= u) {
        return;
    }

    int pivot_idx = l + std::rand() % (u - l + 1);
    int t = x[pivot_idx];

    int a, b;
    fat_partition(x, l, u, t, a, b);

    quicksort(x, l, a - 1);
    quicksort(x, b + 1, u);
}

void print_array(const int x[], int n) {
    for (int i = 0; i < n; i++) {
        if (i > 0) {
            std::cout << ' ';
        }
        std::cout << x[i];
    }
    std::cout << '\n';
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    int arr[] = { 3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, -2, 0, 3 };
    int n = static_cast<int>(sizeof(arr) / sizeof(arr[0]));

    std::cout << "Before: ";
    print_array(arr, n);

    if (n > 0) {
        quicksort(arr, 0, n - 1);
    }

    std::cout << "After:  ";
    print_array(arr, n);

    return 0;
}
