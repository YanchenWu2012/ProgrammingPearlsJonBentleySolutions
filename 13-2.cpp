#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

class RobustIntSet {
private:
    int max_elements_;
    int max_value_; 
    std::vector<int> elements_;

    void validate_value(int t) const {
        if (t < 0 || t >= max_value_) {
            throw std::out_of_range("Value t is outside the allowed range [0, maxval)");
        }
    }

public:
    RobustIntSet(int max_elements, int max_value)
        : max_elements_(max_elements), max_value_(max_value) {
        if (max_elements_ < 0 || max_value_ < 0) {
            throw std::invalid_argument("max_elements and max_value must be non-negative");
        }
        if (max_elements_ > max_value_) {
            throw std::invalid_argument("max_elements cannot exceed max_value");
        }
        elements_.reserve(static_cast<size_t>(max_elements_));
    }

    RobustIntSet(const RobustIntSet&) = default;
    RobustIntSet& operator=(const RobustIntSet&) = default;
    RobustIntSet(RobustIntSet&&) noexcept = default;
    RobustIntSet& operator=(RobustIntSet&&) noexcept = default;
    ~RobustIntSet() = default;

    bool insert(int t) {
        validate_value(t);

        auto it = std::lower_bound(elements_.begin(), elements_.end(), t);
        if (it != elements_.end() && *it == t) {
            return false;
        }

        if (static_cast<int>(elements_.size()) >= max_elements_) {
            throw std::length_error("IntSet has reached max_elements capacity");
        }

        elements_.insert(it, t);
        return true;
    }

    bool remove(int t) {
        validate_value(t);

        auto it = std::lower_bound(elements_.begin(), elements_.end(), t);
        if (it == elements_.end() || *it != t) {
            return false;
        }
        elements_.erase(it);
        return true;
    }

    bool find(int t) const {
        validate_value(t);
        return std::binary_search(elements_.begin(), elements_.end(), t);
    }

    int size() const noexcept {
        return static_cast<int>(elements_.size());
    }

    int capacity() const noexcept {
        return max_elements_;
    }

    int max_value() const noexcept {
        return max_value_;
    }

    bool empty() const noexcept {
        return elements_.empty();
    }

    void clear() noexcept {
        elements_.clear();
    }

    std::size_t report(int* out, std::size_t out_capacity) const {
        if (out == nullptr && out_capacity > 0) {
            throw std::invalid_argument("Output buffer pointer is null");
        }
        if (elements_.size() > out_capacity) {
            throw std::length_error("Output buffer is too small for set contents");
        }
        std::copy(elements_.begin(), elements_.end(), out);
        return elements_.size();
    }

    std::vector<int> to_vector() const {
        return elements_;
    }
};

int main() {
    try {
        RobustIntSet set(5, 100); 

        std::cout << "insert(42): " << set.insert(42) << '\n';
        std::cout << "insert(42): " << set.insert(42) << '\n';
        set.insert(10);
        set.insert(75);
        set.insert(3);

        std::cout << "find(10): " << set.find(10) << '\n';  
        std::cout << "find(11): " << set.find(11) << '\n';
        std::cout << "size(): " << set.size() << '\n';

        int buf[5];
        std::size_t written = set.report(buf, 5);
        std::cout << "Reported elements (" << written << "): ";
        for (std::size_t i = 0; i < written; ++i) {
            std::cout << buf[i] << ' ';
        }
        std::cout << '\n';

        std::cout << "remove(10): " << set.remove(10) << '\n';
        std::cout << "remove(10): " << set.remove(10) << '\n';

        std::cout << "Trying out-of-range insert(150)...\n";
        set.insert(150);
    }
    catch (const std::exception& ex) {
        std::cerr << "Caught expected error: " << ex.what() << '\n';
    }

    return 0;
}
