#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Block {
    string data;
    int next = -1;
    int dbl = -1;
};

class DiskFile {
    vector<Block> blocks;

public:
    DiskFile() : blocks(1) {}

    void append(const string& data) {
        int i = static_cast<int>(blocks.size());
        blocks.push_back({ data, -1, -1 });
        if (i > 1) {
            blocks[i - 1].next = i;
            if (i % 2 == 0) blocks[i / 2].dbl = i;
        }
    }

    string read(int i) const {
        if (i <= 0 || i >= static_cast<int>(blocks.size())) return "";
        int curr = 1;
        int hops = 0;
        int msb = 31 - __builtin_clz(static_cast<unsigned>(i));
        for (int b = msb - 1; b >= 0; --b) {
            curr = blocks[curr].dbl;
            hops++;
            if ((i >> b) & 1) {
                curr = blocks[curr].next;
                hops++;
            }
        }
        cout << "Read block " << i << " in " << hops << " hops: ";
        return blocks[curr].data;
    }
};

int main() {
    DiskFile file;
    for (int i = 1; i <= 32; ++i) {
        file.append("Block_" + to_string(i));
    }
    for (int idx : {1, 5, 13, 27, 32}) {
        cout << file.read(idx) << "\n";
    }
    return 0;
}
