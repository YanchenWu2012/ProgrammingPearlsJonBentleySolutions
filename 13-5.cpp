#include <iostream>

class PoolBSTIntSet {
private:
    struct node {
        int val;
        node* left;
        node* right;
    };

    node* pool;
    node* freenode;
    node* root;

public:
    explicit PoolBSTIntSet(int maxelems)
        : pool(new node[maxelems]), freenode(pool), root(nullptr) {
    }

    ~PoolBSTIntSet() { delete[] pool; }

    void insert(int t) {
        node** pp = &root;
        while (*pp != nullptr && (*pp)->val != t) {
            pp = (t < (*pp)->val) ? &((*pp)->left) : &((*pp)->right);
        }
        if (*pp == nullptr) {
            node* p = freenode++;
            p->val = t;
            p->left = nullptr;
            p->right = nullptr;
            *pp = p;
        }
    }

    bool find(int t) const {
        node* p = root;
        while (p != nullptr && p->val != t) {
            p = (t < p->val) ? p->left : p->right;
        }
        return p != nullptr;
    }
};

int main() {
    PoolBSTIntSet s(10);
    for (int x : {40, 20, 60, 10}) s.insert(x);
    std::cout << "find(20): " << (s.find(20) ? "true" : "false") << '\n';
    return 0;
}
