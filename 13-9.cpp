#include <algorithm>
#include <iostream>
#include <vector>

class ShiftBinsIntSet {
private:
    struct Node {
        int val;
        Node* next;
        Node(int v, Node* n) : val(v), next(n) {}
    };

    unsigned shift_; 
    std::vector<Node*> bins_;

    std::size_t bin_index(int t) const {
        return static_cast<std::size_t>(static_cast<unsigned>(t) >> shift_);
    }

public:
    ShiftBinsIntSet(int maxval, unsigned bin_shift)
        : shift_(bin_shift),
        bins_(static_cast<std::size_t>(static_cast<unsigned>(maxval) >> bin_shift) + 1, nullptr) {
    }

    ~ShiftBinsIntSet() {
        for (Node* head : bins_) {
            while (head != nullptr) {
                Node* next = head->next;
                delete head;
                head = next;
            }
        }
    }

    ShiftBinsIntSet(const ShiftBinsIntSet&) = delete;
    ShiftBinsIntSet& operator=(const ShiftBinsIntSet&) = delete;

    void insert(int t) {
        if (t < 0) return;
        Node** pp = &bins_[bin_index(t)];
        while (*pp != nullptr && (*pp)->val < t) {
            pp = &((*pp)->next);
        }
        if (*pp != nullptr && (*pp)->val == t) {
            return; 
        }
        *pp = new Node(t, *pp);
    }

    bool find(int t) const {
        if (t < 0) return false;
        Node* p = bins_[bin_index(t)];
        while (p != nullptr && p->val < t) {
            p = p->next;
        }
        return p != nullptr && p->val == t;
    }

    void report(std::vector<int>& out) const {
        out.clear();
        for (Node* head : bins_) {
            for (Node* p = head; p != nullptr; p = p->next) {
                out.push_back(p->val);
            }
        }
        std::sort(out.begin(), out.end());
    }
};

int main() {
    ShiftBinsIntSet set(100, 4);

    for (int x : {42, 7, 16, 88, 42, 3, 64}) {
        set.insert(x);
    }

    std::cout << "find(42): " << (set.find(42) ? "true" : "false") << '\n';
    std::cout << "find(43): " << (set.find(43) ? "true" : "false") << '\n';

    std::vector<int> values;
    set.report(values);
    std::cout << "Elements: ";
    for (int v : values) {
        std::cout << v << ' ';
    }
    std::cout << '\n';

    return 0;
}
