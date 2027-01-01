#include <iostream>
#include <vector>
#include <stdexcept>

using namespace std;

class BucketPQ {
    vector<int> count;
    int min_idx;
    int total;

public:
    BucketPQ(int k) : count(k, 0), min_idx(k), total(0) {}

    void insert(int x) {
        if (x < 0 || x >= static_cast<int>(count.size()))
            throw out_of_range("key out of [0, k)");
        count[x]++;
        total++;
        if (x < min_idx) min_idx = x;
    }

    int extractmin() {
        if (total == 0) throw runtime_error("priority queue is empty");
        while (count[min_idx] == 0) min_idx++;
        count[min_idx]--;
        total--;
        return min_idx;
    }

    bool empty() const { return total == 0; }
};

int main() {
    BucketPQ pq(10);
    for (int x : {7, 2, 2, 9, 0, 5, 0, 3, 2}) pq.insert(x);

    cout << "Extracted in order: ";
    while (!pq.empty()) cout << pq.extractmin() << " ";
    cout << "\n";
    return 0;
}
