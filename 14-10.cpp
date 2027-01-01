#include <iostream>
#include <vector>

using namespace std;

vector<int> generate_seeds(int n) {
    vector<int> seeds = {1};
    while (static_cast<int>(seeds.size()) < n) {
        int m = static_cast<int>(seeds.size()) * 2 + 1;
        vector<int> next;
        next.reserve(seeds.size() * 2);
        for (int s : seeds) {
            next.push_back(s);
            next.push_back(m - s);
        }
        seeds = move(next);
    }
    return seeds;
}

int main() {
    int n = 8;
    auto seeds = generate_seeds(n);
    cout << "Bracket seeding for " << n << " players:\n";
    for (int i = 0; i < n; i += 2) {
        cout << "Match " << (i / 2 + 1) << ": Seed " << seeds[i]
             << " vs Seed " << seeds[i + 1] << "\n";
    }
    return 0;
}
