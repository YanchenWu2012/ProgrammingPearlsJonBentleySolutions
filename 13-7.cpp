#include <iostream>

class SentinelBST {
private:
    struct node {
        int val;
        node* left;
        node* right;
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
    SentinelBST() : sentinel(new node{ 0, nullptr, nullptr }), root(sentinel) {
        sentinel->left = sentinel;
        sentinel->right = sentinel;
    }

    ~SentinelBST() {
        destroy(root);
        delete sentinel;
    }

    void insert(int t) {
        sentinel->val = t;
        node** pp = &root;
        while ((*pp)->val != t) {
            pp = (t < (*pp)->val) ? &((*pp)->left) : &((*pp)->right);
        }
        if (*pp == sentinel) {
            *pp = new node{ t, sentinel, sentinel };
        }
    }

    bool find(int t) const {
        sentinel->val = t;
        node* p = root;
        while (p->val != t) {
            p = (t < p->val) ? p->left : p->right;
        }
        return p != sentinel;
    }
};

int main() {
    SentinelBST bst;
    for (int x : {40, 20, 60, 30}) bst.insert(x);
    std::cout << "find(30): " << (bst.find(30) ? "true" : "false") << '\n';
    std::cout << "find(80): " << (bst.find(80) ? "true" : "false") << '\n';
    return 0;
}
