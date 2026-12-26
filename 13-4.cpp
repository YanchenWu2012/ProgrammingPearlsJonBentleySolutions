#include <iostream>

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v, ListNode* n) : val(v), next(n) {}
};

class SortedList {
private:
    ListNode* head;
    ListNode* sentinel;

public:
    SortedList() {
        sentinel = new ListNode(1e9, nullptr);
        head = sentinel;
    }

    ~SortedList() {
        ListNode* cur = head;
        while (cur != sentinel) {
            ListNode* next = cur->next;
            delete cur;
            cur = next;
        }
        delete sentinel;
    }

    void insert(int t) {
        ListNode** pp = &head;
        while ((*pp)->val < t) {
            pp = &((*pp)->next);
        }
        if ((*pp)->val == t) return;
        *pp = new ListNode(t, *pp);
    }

    void print() const {
        for (ListNode* cur = head; cur != sentinel; cur = cur->next) {
            std::cout << cur->val << ' ';
        }
        std::cout << '\n';
    }
};

int main() {
    SortedList list;
    for (int x : {25, 10, 40, 10, 5}) list.insert(x);
    list.print();
    return 0;
}
