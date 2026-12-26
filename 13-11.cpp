#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <unordered_set>
#include <vector>

int bigrand() {
    return (static_cast<int>(std::rand()) & 0x7FFF) * 32768 +
        (static_cast<int>(std::rand()) & 0x7FFF);
}

void fast_sorted_sample(int m, int n, std::vector<int>& out) {
    out.clear();
    if (m <= 0 || n <= 0) return;
    if (m > n) m = n;

    if (m * 2 >= n) {
        out.reserve(m);
        int select = m, remaining = n;
        for (int i = 0; i < n && select > 0; i++) {
            if ((bigrand() % remaining) < select) {
                out.push_back(i);
                select--;
            }
            remaining--;
        }
        return;
    }

    std::unordered_set<int> seen;
    seen.reserve(static_cast<size_t>(m) * 2);
    out.reserve(m);
    for (int j = n - m; j < n; j++) {
        int t = bigrand() % (j + 1);
        if (!seen.insert(t).second) {
            seen.insert(j);
            out.push_back(j);
        }
        else {
            out.push_back(t);
        }
    }
    std::sort(out.begin(), out.end());
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    std::vector<int> out;
    fast_sorted_sample(8, 50, out);
    for (int x : out) std::cout << x << ' ';
    std::cout << '\n';
    return 0;
}
