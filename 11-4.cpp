#include <iostream>
#include <utility>
#include <vector>

using namespace std;

int part(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; ++j) {
        if (arr[j] <= pivot) {
            ++i;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void qs(vector<int>& arr, int low, int high) {
    while (low < high) {
        int pi = part(arr, low, high);

        if (pi - low < high - pi) {
            qs(arr, low, pi - 1);
            low = pi + 1;
        }
        else {
            qs(arr, pi + 1, high);
            high = pi - 1;
        }
    }
}

int main() {
    vector<int> arr = { 34, 7, 23, 32, 5, 62, 19, 1 };

    if (!arr.empty()) {
        qs(arr, 0, static_cast<int>(arr.size()) - 1);
    }

    for (size_t i = 0; i < arr.size(); ++i) {
        if (i > 0) {
            cout << ' ';
        }
        cout << arr[i];
    }
    cout << '\n';

    return 0;
}
