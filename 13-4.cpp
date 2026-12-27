#include <iostream>
#include <vector>

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v, ListNode* n) : val(v), next(n) {}
};

void insert_list(ListNode*& head, int t) {
    ListNode** pp = &head;
    while (*pp != nullptr && (*pp)->val < t) {
        pp = &((*pp)->next);
    }
    if (*pp != nullptr && (*pp)->val == t) {
        return;
    }
    *pp = new ListNode(t, *pp);
}

void insert_bins(std::vector<ListNode*>& bins, int maxval, int t) {
    int idx = (t * static_cast<int>(bins.size())) / (maxval + 1);
    insert_list(bins[idx], t);
}

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

void insert_bst(TreeNode*& root, int t) {
    TreeNode** pp = &root;
    while (*pp != nullptr && (*pp)->val != t) {
        pp = (t < (*pp)->val) ? &((*pp)->left) : &((*pp)->right);
    }
    if (*pp == nullptr) {
        *pp = new TreeNode(t);
    }
}

void print_list(ListNode* head) {
    for (ListNode* p = head; p != nullptr; p = p->next) {
        std::cout << p->val << ' ';
    }
    std::cout << '\n';
}

void print_inorder(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    print_inorder(root->left);
    std::cout << root->val << ' ';
    print_inorder(root->right);
}

int main() {
    ListNode* list_head = nullptr;
    for (int x : {30, 10, 20, 10}) {
        insert_list(list_head, x);
    }
    print_list(list_head);

    std::vector<ListNode*> bins(4, nullptr);
    for (int x : {5, 35, 70, 95, 12}) {
        insert_bins(bins, 100, x);
    }
    for (size_t i = 0; i < bins.size(); ++i) {
        std::cout << "Bin " << i << ": ";
        print_list(bins[i]);
    }

    TreeNode* bst_root = nullptr;
    for (int x : {50, 25, 75, 10, 30}) {
        insert_bst(bst_root, x);
    }
    print_inorder(bst_root);
    std::cout << '\n';

    return 0;
}
