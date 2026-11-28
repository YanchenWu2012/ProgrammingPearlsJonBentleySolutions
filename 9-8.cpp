#include <iostream>
#include <climits>

int find_max_boundary(int arr[], int n) {
    if (n <= 0) return -1;

    int last = arr[n - 1];
    arr[n - 1] = INT_MAX;

    int max_val = arr[0];
    int i = 0;

    while (1) {
        
        if (arr[i] == INT_MAX && i == n - 1) {
            break;
        }

        if (arr[i] > max_val) {
            max_val = arr[i];
        }
        i++;
    }

    arr[n - 1] = last;

    if (last > max_val) {
        max_val = last;
    }

    return max_val;
}

int main() {
    int arr1[] = { 3, 1, 4, 1, 5, 9, 2, 6 };
    int n1 = sizeof(arr1) / sizeof(arr1[0]);

    std::cout << "Max value in arr1: " << find_max_boundary(arr1, n1) << " (Expected: 9)\n";

    int arr2[] = { 10, 20, 5, 30, 50 };
    int n2 = sizeof(arr2) / sizeof(arr2[0]);

    std::cout << "Max value in arr2: " << find_max_boundary(arr2, n2) << " (Expected: 50)\n";

    int arr3[] = { 42 };
    int n3 = sizeof(arr3) / sizeof(arr3[0]);

    std::cout << "Max value in arr3: " << find_max_boundary(arr3, n3) << " (Expected: 42)\n";

    return 0;
}
