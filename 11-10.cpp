#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <algorithm>
#include <ctime>

using namespace std;

long long comparisons = 0;

void quicksort(vector<int>& x, int l, int u) {
    if (l >= u) return;

    int pivot = x[l + rand() % (u - l + 1)];
    int lt = l;      
    int gt = u;    
    int i = l;  

    while (i <= gt) {
        comparisons++;
        if (x[i] < pivot) {
            swap(x[lt++], x[i++]);
        }
        else {
            comparisons++;
            if (x[i] > pivot) {
                swap(x[i], x[gt--]);
            }
            else {
                i++;
            }
        }
    }

    quicksort(x, l, lt - 1);
    quicksort(x, gt + 1, u);
}

void run_trial(string label, vector<int> arr) {
    comparisons = 0;
    auto start = chrono::high_resolution_clock::now();
    quicksort(arr, 0, static_cast<int>(arr.size()) - 1);
    auto end = chrono::high_resolution_clock::now();

    double ms = chrono::duration<double, milli>(end - start).count();
    cout << left << setw(12) << label
        << " | n = " << setw(8) << arr.size()
        << " | Time: " << setw(8) << fixed << setprecision(3) << ms << " ms"
        << " | Comparisons: " << comparisons << endl;
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    vector<int> sizes = { 10000, 50000, 100000, 500000 };

    for (int n : sizes) {
        vector<int> random_arr(n);
        for (int i = 0; i < n; i++) random_arr[i] = rand();

        vector<int> sorted_arr = random_arr;
        sort(sorted_arr.begin(), sorted_arr.end());

        vector<int> equal_arr(n, 42);

        run_trial("Random", random_arr);
        run_trial("Sorted", sorted_arr);
        run_trial("All Equal", equal_arr);
        cout << string(65, '-') << endl;
    }

    return 0;
}
