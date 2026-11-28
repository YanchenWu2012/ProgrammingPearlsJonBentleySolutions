#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>

#define BAD_MAX(a, b) ((a) > (b) ? (a) : (b))

long long call_count = 0;

float arrmax_macro(const std::vector<float>& x, int n) {
    ++call_count;
    if (n == 1) {
        return x[0];
    }
    return BAD_MAX(x[n - 1], arrmax_macro(x, n - 1));
}

float arrmax_safe(const std::vector<float>& x, int n) {
    ++call_count;
    if (n == 1) {
        return x[0];
    }
    return std::max(x[n - 1], arrmax_safe(x, n - 1));
}

int main() {
    std::cout << std::left
        << std::setw(6) << "n"
        << std::setw(24) << "Macro: Increasing O(n)"
        << std::setw(26) << "Macro: Decreasing O(2^n)"
        << std::setw(20) << "std::max O(n)" << "\n";
    std::cout << std::string(76, '-') << "\n";

    for (int n = 1; n <= 10; ++n) {
        std::vector<float> increasing(n);
        std::vector<float> decreasing(n);

        for (int i = 0; i < n; ++i) {
            increasing[i] = static_cast<float>(i + 1);
            decreasing[i] = static_cast<float>(n - i);
        }

        call_count = 0;
        arrmax_macro(increasing, n);
        long long inc_calls = call_count;

        call_count = 0;
        arrmax_macro(decreasing, n);
        long long dec_calls = call_count;

        call_count = 0;
        arrmax_safe(decreasing, n);
        long long safe_calls = call_count;

        std::cout << std::left
            << std::setw(6) << n
            << std::setw(24) << inc_calls
            << std::setw(26) << dec_calls
            << std::setw(20) << safe_calls << "\n";
    }

    return 0;
}
