#include <fstream>
#include <iostream>
#include <random>
#include <string>

bool select_random_line(std::istream& in, std::string& chosen_line, std::mt19937_64& gen) {
    std::string line;
    long long count = 0;

    while (std::getline(in, line)) {
        ++count;
        std::uniform_int_distribution<long long> dist(1, count);
        if (dist(gen) == 1) {
            chosen_line = std::move(line);
        }
    }
    return count > 0;
}

int main() {
    std::mt19937_64 gen(std::random_device{}());
    std::string picked;
    if (select_random_line(std::cin, picked, gen)) {
        std::cout << "Selected line: " << picked << '\n';
    }
    else {
        std::cout << "Empty input.\n";
    }
    return 0;
}
