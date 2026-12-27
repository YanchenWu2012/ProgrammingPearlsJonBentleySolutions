#include <iostream>
#include <vector>

template <typename Node>
class NodePool {
private:
    std::vector<Node> pool;
    std::size_t next_free = 0;

public:
    explicit NodePool(std::size_t max_nodes) : pool(max_nodes) {}

    Node* allocate() {
        if (next_free >= pool.size()) {
            return nullptr; // pool exhausted
        }
        return &pool[next_free++];
    }

    void reset() {
        next_free = 0;
    }

    std::size_t used() const {
        return next_free;
    }
};

class PooledListIntSet {
private:
    struct Node {
        int val;
        Node* next;
    };

    NodePool<Node> pool;
    Node* head = nullptr;

public:
    explicit PooledListIntSet(std::size_t max_elements) : pool(max_elements) {}

    bool insert(int t) {
        Node** pp = &head;
        while (*pp != nullptr && (*pp)->val < t) {
            pp = &((*pp)->next);
        }
        if (*pp != nullptr && (*pp)->val == t) {
            return false; // already present
        }
        Node* n = pool.allocate();
        if (n == nullptr) return false;
        n->val = t;
        n->next = *pp;
        *pp = n;
        return true;
    }

    void report(std::vector<int>& out) const {
        out.clear();
        for (Node* p = head; p != nullptr; p = p->next) {
            out.push_back(p->val);
        }
    }

    std::size_t allocated_nodes() const { return pool.used(); }
};

class PooledBinsIntSet {
private:
    struct Node {
        int val;
        Node* next;
    };

    int maxval;
    int num_bins;
    NodePool<Node> pool;
    std::vector<Node*> bins;

    int bin_index(int t) const {
        return (t * num_bins) / (maxval + 1);
    }

public:
    PooledBinsIntSet(std::size_t max_elements, int max_value, int n_bins)
        : maxval(max_value),
        num_bins(n_bins > 0 ? n_bins : 1),
        pool(max_elements),
        bins(num_bins, nullptr) {
    }

    bool insert(int t) {
        if (t < 0 || t > maxval) return false;
        Node** pp = &bins[bin_index(t)];
        while (*pp != nullptr && (*pp)->val < t) {
            pp = &((*pp)->next);
        }
        if (*pp != nullptr && (*pp)->val == t) {
            return false;
        }
        Node* n = pool.allocate();
        if (n == nullptr) return false;
        n->val = t;
        n->next = *pp;
        *pp = n;
        return true;
    }

    void report(std::vector<int>& out) const {
        out.clear();
        for (Node* head : bins) {
            for (Node* p = head; p != nullptr; p = p->next) {
                out.push_back(p->val);
            }
        }
    }

    std::size_t allocated_nodes() const { return pool.used(); }
};

class PooledBSTIntSet {
private:
    struct Node {
        int val;
        Node* left;
        Node* right;
    };

    NodePool<Node> pool;
    Node* root = nullptr;

    void inorder(Node* p, std::vector<int>& out) const {
        if (p == nullptr) return;
        inorder(p->left, out);
        out.push_back(p->val);
        inorder(p->right, out);
    }

public:
    explicit PooledBSTIntSet(std::size_t max_elements) : pool(max_elements) {}

    bool insert(int t) {
        Node** pp = &root;
        while (*pp != nullptr && (*pp)->val != t) {
            pp = (t < (*pp)->val) ? &((*pp)->left) : &((*pp)->right);
        }
        if (*pp != nullptr) {
            return false;
        }
        Node* n = pool.allocate();
        if (n == nullptr) return false;
        n->val = t;
        n->left = nullptr;
        n->right = nullptr;
        *pp = n;
        return true;
    }

    void report(std::vector<int>& out) const {
        out.clear();
        inorder(root, out);
    }

    std::size_t allocated_nodes() const { return pool.used(); }
};

int main() {
    const int sample[] = { 42, 15, 88, 23, 42, 7, 64, 19 };
    std::vector<int> out;

    //ll
    PooledListIntSet list_set(8);
    for (int x : sample) list_set.insert(x);
    list_set.report(out);
    std::cout << "List (" << list_set.allocated_nodes() << " pool nodes used): ";
    for (int v : out) std::cout << v << ' ';
    std::cout << '\n';

    // Bins
    PooledBinsIntSet bins_set(8, 100, 4);
    for (int x : sample) bins_set.insert(x);
    bins_set.report(out);
    std::cout << "Bins (" << bins_set.allocated_nodes() << " pool nodes used): ";
    for (int v : out) std::cout << v << ' ';
    std::cout << '\n';

    //bst
    PooledBSTIntSet bst_set(8);
    for (int x : sample) bst_set.insert(x);
    bst_set.report(out);
    std::cout << "BST  (" << bst_set.allocated_nodes() << " pool nodes used): ";
    for (int v : out) std::cout << v << ' ';
    std::cout << '\n';

    return 0;
}
