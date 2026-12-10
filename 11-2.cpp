#include <vector>
#include <utility>

int partitionLomutoSentinel(std::vector<int>& x, int l, int u) {
    int pivot = x[l];
    int i = u;

    for (int j = u; j > l; --j) {
        if (x[j] > pivot) {
            std::swap(x[i], x[j]);
            --i;
        }
    }

    if (i != l) {
        std::swap(x[l], x[i]);
    }
    return i;
}

void quicksortLomutoSentinel(std::vector<int>& x, int l, int u) {
    if (l >= u) return;
    int p = partitionLomutoSentinel(x, l, u);
    quicksortLomutoSentinel(x, l, p - 1);
    quicksortLomutoSentinel(x, p + 1, u);
}
