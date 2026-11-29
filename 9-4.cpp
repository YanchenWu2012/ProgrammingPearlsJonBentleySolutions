#include <iostream>
#include <chrono>
#include <algorithm>
#include <random>

#define MAX_MACRO(a, b) ((a) > (b) ? (a) : (b))

int main() {
    constexpr int iterations = 1'000'000'000;

    volatile int x = 42;
    volatile int y = 84;

    //Macro
    auto start_macro = std::chrono::high_resolution_clock::now();

    long long macro_result = 0;
    for (int i = 0; i < iterations; ++i) {
        macro_result += MAX_MACRO(x + (i % 2), y);
    }

    auto end_macro = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> macro_duration = end_macro - start_macro;

    //std::max
    auto start_std = std::chrono::high_resolution_clock::now();

    long long std_result = 0;
    for (int i = 0; i < iterations; ++i) {
        std_result += std::max((int)(x + (i % 2)), (int)y);
    }

    auto end_std = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> std_duration = end_std - start_std;

    std::cout << "Iterations: " << iterations << "\n\n";
    std::cout << "Macro time:     " << macro_duration.count() << " ms\n";
    std::cout << "std::max time:  " << std_duration.count() << " ms\n";

    if (macro_result == 0 && std_result == 0) std::cout << "";

    return 0;
}
