#include <iostream>
#include <vector>
#include <algorithm>
#include <string>


using namespace std;

class ImplicitBST {
    vector<int> t;
    int n;

    void build(const vector<int>& a, int l, int r, int i) {
        if (l > r || i >= static_cast<int>(t.size())) return;
        int mid = l + (r - l) / 2;
        t[i] = a[mid];
        build(a, l, mid - 1, 2 * i);
        build(a, mid + 1, r, 2 * i + 1);
    }

public:
    ImplicitBST(const vector<int>& sorted_arr) : n(static_cast<int>(sorted_arr.size())) {
        int cap = 1;
        while (cap - 1 < n) cap <<= 1;
        t.assign(cap, -1);
        build(sorted_arr, 0, n - 1, 1);
    }

    int search(int target) const {
        int i = 1;
        while (i < static_cast<int>(t.size()) && t[i] != -1) {
            if (t[i] == target) return i;
            i = 2 * i + (target > t[i] ? 1 : 0);
        }
        return -1;
    }
};

int main() {
    vector<int> sorted = { 2, 5, 8, 12, 16, 23, 38, 56, 72, 91, 100, 120, 150, 200, 250 };
    ImplicitBST bst(sorted);

    for (int q : {2, 23, 91, 99, 250}) {
        int pos = bst.search(q);
        cout << "Search " << q << ": " << (pos != -1 ? "found at index " + std::to_string(pos) : "not found") << "\n";
    }
    return 0;
}
