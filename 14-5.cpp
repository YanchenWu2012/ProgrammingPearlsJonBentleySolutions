#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

class FirstFitBinPacker {
    int size;
    vector<double> tree;

public:
    FirstFitBinPacker(int max_bins) {
        size = 1;
        while (size < max_bins) size <<= 1;
        tree.assign(2 * size, 1.0);
        for (int i = size - 1; i >= 1; --i) {
            tree[i] = max(tree[2 * i], tree[2 * i + 1]);
        }
    }

    int insert(double weight) {
        int i = 1;
        while (i < size) {
            if (tree[2 * i] >= weight - 1e-9) {
                i = 2 * i;
            }
            else {
                i = 2 * i + 1;
            }
        }
        int bin_idx = i - size;
        tree[i] -= weight;
        for (i /= 2; i >= 1; i /= 2) {
            tree[i] = max(tree[2 * i], tree[2 * i + 1]);
        }
        return bin_idx;
    }
};

int main() {
    vector<double> weights = { 0.7, 0.2, 0.6, 0.4, 0.3, 0.5, 0.2, 0.8 };
    FirstFitBinPacker packer(static_cast<int>(weights.size()));

    for (size_t i = 0; i < weights.size(); ++i) {
        int bin = packer.insert(weights[i]);
        cout << "Item " << i << " (w=" << weights[i] << ") -> Bin " << bin << "\n";
    }
    return 0;
}
