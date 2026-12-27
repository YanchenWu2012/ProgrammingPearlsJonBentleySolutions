#include <bit>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <vector>

class ParallelBitVector {
private:
    using Word = std::uint64_t;
    static constexpr int WORD_BITS = 64;

    int maxval_;
    std::vector<Word> words_;

public:
    explicit ParallelBitVector(int maxval)
        : maxval_(maxval > 0 ? maxval : 0),
        words_((static_cast<std::size_t>(maxval_) + WORD_BITS - 1) / WORD_BITS, 0ULL) {
    }

    void clear() {
        if (!words_.empty()) {
            std::memset(words_.data(), 0, words_.size() * sizeof(Word));
        }
    }

    void insert(int t) {
        if (0 <= t && t < maxval_) {
            const std::size_t word_idx = static_cast<std::size_t>(t) / WORD_BITS;
            const int bit_idx = t % WORD_BITS;
            words_[word_idx] |= (Word{ 1 } << bit_idx);
        }
    }

    void report(std::vector<int>& out) const {
        out.clear();
        for (std::size_t w = 0; w < words_.size(); ++w) {
            Word x = words_[w];
            while (x != 0ULL) {
                const int bit = std::countr_zero(x);
                const int val = static_cast<int>(w) * WORD_BITS + bit;
                if (val < maxval_) {
                    out.push_back(val);
                }
                x &= (x - 1ULL);
            }
        }
    }
};

int main() {
    ParallelBitVector bv(200);
    bv.clear();

    for (int x : {0, 5, 63, 64, 128, 199}) {
        bv.insert(x);
    }

    std::vector<int> elements;
    bv.report(elements);

    std::cout << "Reported set elements: ";
    for (int v : elements) {
        std::cout << v << ' ';
    }
    std::cout << '\n';

    return 0;
}
