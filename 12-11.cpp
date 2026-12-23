#include <algorithm>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

bool play_once(std::vector<int>& card, std::vector<int>& rub_order, std::mt19937_64& gen) {
    std::shuffle(card.begin(), card.end(), gen);
    std::shuffle(rub_order.begin(), rub_order.end(), gen);

    bool found_1 = false;
    bool found_2 = false;

    for (int spot : rub_order) {
        int val = card[spot];
        if (val == 3) {
            return false; // Lose immediately
        }
        if (val == 1) found_1 = true;
        if (val == 2) found_2 = true;
        if (found_1 && found_2) {
            return true;  // Win
        }
    }
    return false;
}

int main() {
    std::mt19937_64 gen(std::random_device{}());
    std::vector<int> card(16);
    std::iota(card.begin(), card.end(), 1);

    std::vector<int> rub_order(16);
    std::iota(rub_order.begin(), rub_order.end(), 0);

    const int trials = 1'000'000;
    int wins = 0;
    for (int t = 0; t < trials; ++t) {
        if (play_once(card, rub_order, gen)) ++wins;
    }

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Estimated win probability: " << static_cast<double>(wins) / trials
        << " (exact = " << (1.0 / 3.0) << ")\n";
    return 0;
}
