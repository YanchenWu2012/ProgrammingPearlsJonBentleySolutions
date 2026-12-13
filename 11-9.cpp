#include <iostream>
#include <vector>
#include <cstdlib>
#include <algorithm>

using namespace std;

int partition(vector<int>& x, int l, int u) {
    int pivot_idx = l + rand() % (u - l + 1);
    swap(x[l], x[pivot_idx]);

    int t = x[l];
    int m = l;
    for (int i = l + 1; i <= u; i++) {
        if (x[i] < t) {
            swap(x[++m], x[i]);
        }
    }
    swap(x[l], x[m]);
    return m;
}

int quickselect(vector<int>& x, int l, int u, int k) {
    while (l <= u) {
        int m = partition(x, l, u);
        if (m == k) {
            return x[m];
        }
        else if (k < m) {
            u = m - 1;
        }
        else {
            l = m + 1;
        }
    }
    return -1; 
}

int main() {
    vector<int> x = { 34, 7, 23, 32, 5, 62 };
    int k = 3;

    cout << "the  " << k  << " smallest element is: "
        << quickselect(x, 0, x.size() - 1, k- 1) << endl;
    return 0;
}
