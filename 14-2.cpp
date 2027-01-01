#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

using namespace std;

class MinHeap {
public:
    vector<int> x; 
    int n;

    MinHeap(const vector<int>& vals) : x(1, 0), n(static_cast<int>(vals.size())) {
        x.insert(x.end(), vals.begin(), vals.end());
        for (int i = n / 2; i >= 1; --i) {
            siftdown(i, n);
        }
    }

    void siftdown(int l, int u) {
        int i = l;
        while (true) {
            int c = 2 * i;
            if (c > u) break;
            if (c + 1 <= u && x[c + 1] < x[c]) {
                c++;
            }
            if (x[i] <= x[c]) break;
            swap(x[i], x[c]);
            i = c;
        }
    }

    bool is_valid_heap() const {
        for (int i = 1; i <= n / 2; ++i) {
            int l = 2 * i, r = 2 * i + 1;
            if (l <= n && x[i] > x[l]) return false;
            if (r <= n && x[i] > x[r]) return false;
        }
        return true;
    }

    void print() const {
        for (int i = 1; i <= n; ++i) cout << x[i] << " ";
        cout << "\n";
    }
};

void heapsort_ascending(vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    vector<int> x(1, 0);
    x.insert(x.end(), arr.begin(), arr.end());

    auto max_siftdown = [&](int l, int u) {
        int i = l;
        while (true) {
            int c = 2 * i;
            if (c > u) break;
            if (c + 1 <= u && x[c + 1] > x[c]) c++;
            if (x[i] >= x[c]) break;
            swap(x[i], x[c]);
            i = c;
        }
        };

    for (int i = n / 2; i >= 1; --i) max_siftdown(i, n);
    for (int i = n; i >= 2; --i) {
        swap(x[1], x[i]);
        max_siftdown(1, i - 1);
    }
    for (int i = 0; i < n; ++i) arr[i] = x[i + 1];
}

int main() {
    vector<int> data = { 42, 15, 8, 23, 4, 16, 9, 55, 1 };
    MinHeap h(data);
    assert(h.is_valid_heap());
    cout << "Min-heap array: ";
    h.print();

    heapsort_ascending(data);
    cout << "Heapsorted:     ";
    for (int v : data) cout << v << " ";
    cout << "\n";
    return 0;
}
