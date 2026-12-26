#include <iostream>

class SentinelBST {
private:
    struct node {
        int val;
        node* left;
        node* right;

        node(int v, node* l = nullptr, node* r = nullptr)
            : val(v), left(l), right(r) {
        }
    };

    mutable node* sentinel;
    node* root;

    void destroy(node* p) {
        if (p != sentinel) {
            destroy(p->left);
            destroy(p->right);
            delete p;
        }
    }

public:
    SentinelBST() {
        sentinel = new node(0);
        sentinel->left = sentinel;
        sentinel->right = sentinel;
        root = sentinel;
    }

    ~SentinelBST() {
        destroy(root);
        delete sentinel;
    }

    SentinelBST(const SentinelBST&) = delete;
    SentinelBST& operator=(const SentinelBST&) = delete;

    void insert(int t) {
        sentinel->val = t;
        node** pp = &root;
        while ((*pp)->val != t) {
            pp = (t < (*pp)->val) ? &((*pp)->left) : &((*pp)->right);
        }
        if (*pp == sentinel) {
            *pp = new node(t, sentinel, sentinel);
        }
    }

    bool find(int t) const {
        sentinel->val = t;
        node* p = root;
        while (p->val != t)
            p = (t < p->val) ? p->left : p->right;
        return p != sentinel;
    }
};

int main() {
    SentinelBST bst;
    for (int x : {40, 20, 60, 10, 30, 50, 70}) {
        bst.insert(x);
    }

    for (int q : {30, 70, 25, 100}) {
        std::cout << "find(" << q << ") = "
            << (bst.find(q) ? "true" : "false") << '\n';
    }

    return 0;
}
