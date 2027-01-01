#include <iostream>
#include <utility>
#include <vector>

void siftDown(std::vector<int>& data, int limit, int root) {
    while (true) {
        int top = root;
        int left = 2 * root + 1;
        int right = 2 * root + 2;

        if (left < limit && data[left] > data[top]) top = left;
        if (right < limit && data[right] > data[top]) top = right;
        if (top == root) break;

        std::swap(data[root], data[top]);
        root = top;
    }
}

void sortHeap(std::vector<int>& data) {
    int count = static_cast<int>(data.size());

    for (int idx = count / 2 - 1; idx >= 0; --idx)
        siftDown(data, count, idx);

    for (int end = count - 1; end > 0; --end) {
        std::swap(data[0], data[end]);
        siftDown(data, end, 0);
    }
}

int main() {
    std::vector<int> values = { 42, 17, 8, 99, 23, 4 };
    sortHeap(values);

    for (int val : values) std::cout << val << ' ';
    return 0;
}
