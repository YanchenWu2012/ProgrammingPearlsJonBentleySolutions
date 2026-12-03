#include <iostream>
#include <vector>

struct Node {
    int row;
    int pointnum;
    Node* next;

    Node(int r, int val, Node* nxt = nullptr)
        : row(r), pointnum(val), next(nxt) {
    }
};

class SparseMatrix {
private:
    int numCols;
    std::vector<Node*> colhead;

public:
    SparseMatrix(int cols) : numCols(cols), colhead(cols, nullptr) {}

    void insert(int col, int row, int pointnum) {
        if (col < 0 || col >= numCols) {
            std::cerr << "Invalid column index\n";
            return;
        }

        Node* newNode = new Node(row, pointnum);

        if (colhead[col] == nullptr || colhead[col]->row > row) {
            newNode->next = colhead[col];
            colhead[col] = newNode;
            return;
        }

        Node* current = colhead[col];
        while (current->next != nullptr && current->next->row < row) {
            current = current->next;
        }

        if (current->row == row) {
            current->pointnum = pointnum;
            delete newNode;
        }
        else {
            newNode->next = current->next;
            current->next = newNode;
        }
    }

 
    int search(int i, int j) const {
        if (i < 0 || i >= numCols) return -1;

        for (Node* p = colhead[i]; p != nullptr; p = p->next) {
            if (p->row == j) {
                return p->pointnum;
            }
        }
        return -1; 
    }

   
    void printStructure() const {
        std::cout << "- Layout -\n";
        for (int i = 0; i < numCols; ++i) {
            std::cout << "colhead[" << i << "] -> ";
            Node* p = colhead[i];
            if (!p) {
                std::cout << "NULL\n";
                continue;
            }
            while (p != nullptr) {
                std::cout << "[row: " << p->row << " | pt: " << p->pointnum << "] -> ";
                p = p->next;
            }
            std::cout << "NULL\n";
        }
        std::cout << "-------------------------------------\n\n";
    }

    ~SparseMatrix() {
        for (int i = 0; i < numCols; ++i) {
            Node* current = colhead[i];
            while (current != nullptr) {
                Node* nextNode = current->next;
                delete current;
                current = nextNode;
            }
        }
    }
};

int main() {
    SparseMatrix map(200);

    map.insert(0, 2, 17);
    map.insert(0, 5, 538);
    map.insert(0, 126, 1053);

    map.insert(1, 1, 98);
    map.insert(1, 138, 15);


    std::cout << "Showing first 4 columns:\n";
    for (int i = 0; i < 4; ++i) {
        std::cout << "Col " << i << ": ";
        if (i == 0) std::cout << "(0,5) = " << map.search(0, 5) << "\n";
        else if (i == 1) std::cout << "(1,138) = " << map.search(1, 138) << "\n";
        else if (i == 2) std::cout << "(2,10) = " << map.search(2, 10) << " (Empty)\n";
        else std::cout << "(3,0) = " << map.search(3, 0) << " (Empty)\n";
    }
    std::cout << "\n";

    SparseMatrix visualDemo(4);
    visualDemo.insert(0, 2, 17);
    visualDemo.insert(0, 5, 538);
    visualDemo.insert(0, 126, 1053);
    visualDemo.insert(1, 1, 98);
    visualDemo.insert(1, 138, 15);

    visualDemo.printStructure();

    return 0;
}
