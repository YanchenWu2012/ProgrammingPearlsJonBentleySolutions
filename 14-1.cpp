#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <queue>
#include <random>
#include <vector>

template <typename T>
class SequentialPriorityQueue {
public:
    void push(const T& value) {
        data_.push_back(value);
    }

    bool empty() const {
        return data_.empty();
    }

    const T& top() const {
        auto it = std::max_element(data_.begin(), data_.end());
        return *it;
    }

    void pop() {
        auto it = std::max_element(data_.begin(), data_.end());
        if (it != data_.end()) {
            *it = std::move(data_.back());
            data_.pop_back();
        }
    }

private:
    std::vector<T> data_;
};

template <typename Func>
double measure_ms(Func&& fn) {
    auto start = std::chrono::steady_clock::now();
    fn();
    auto end = std::chrono::steady_clock::now();
    std::chrono::duration<double, std::milli> elapsed = end - start;
    return elapsed.count();
}

template <typename T>
void do_not_optimize(const T& val) {
    static volatile T sink;
    sink = val;
}

int main() {
    std::mt19937_64 rng(42); 
    std::vector<std::size_t> sizes = { 1000, 5000, 10000, 25000, 50000 };

    std::cout << std::left
        << std::setw(12) << "Input Size"
        << std::setw(18) << "Heap PQ (ms)"
        << std::setw(22) << "Sequential PQ (ms)"
        << std::setw(14) << "Slowdown" << "\n";
    std::cout << std::string(66, '-') << "\n";

    for (std::size_t n : sizes) {
        std::vector<int> input(n);
        for (std::size_t i = 0; i < n; ++i) {
            input[i] = static_cast<int>(rng());
        }

        long long heap_checksum = 0;
        double heap_ms = measure_ms([&]() {
            std::priority_queue<int> pq;
            for (int x : input) {
                pq.push(x);
            }
            while (!pq.empty()) {
                heap_checksum += pq.top();
                pq.pop();
            }
            });
        do_not_optimize(heap_checksum);

        long long seq_checksum = 0;
        double seq_ms = measure_ms([&]() {
            SequentialPriorityQueue<int> seq_pq;
            for (int x : input) {
                seq_pq.push(x);
            }
            while (!seq_pq.empty()) {
                seq_checksum += seq_pq.top();
                seq_pq.pop();
            }
            });
        do_not_optimize(seq_checksum);

        double ratio = (heap_ms > 0.0) ? (seq_ms / heap_ms) : 0.0;

        std::cout << std::left
            << std::setw(12) << n
            << std::setw(18) << std::fixed << std::setprecision(3) << heap_ms
            << std::setw(22) << std::fixed << std::setprecision(3) << seq_ms
            << std::fixed << std::setprecision(1) << ratio << "x\n";
    }

    return 0;
}
