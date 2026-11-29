#include <iostream>
#include <vector>
#include <chrono>
#include <numeric>

int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

//%
void rotate_modulo(std::vector<int>& vec, int rotdist) {
    int n = vec.size();
    rotdist = rotdist % n;
    if (rotdist == 0) return;

    int cycles = gcd(n, rotdist);
    for (int i = 0; i < cycles; ++i) {
        int temp = vec[i];
        int j = i;
        while (true) {
            int k = (j + rotdist) % n;
            if (k == i) break;
            vec[j] = vec[k];
            j = k;
        }
        vec[j] = temp;
    }
}

// if
void rotate_if(std::vector<int>& vec, int rotdist) {
    int n = vec.size();
    if (rotdist >= n) rotdist = rotdist % n;
    if (rotdist == 0) return;

    int cycles = gcd(n, rotdist);
    for (int i = 0; i < cycles; ++i) {
        int temp = vec[i];
        int j = i;
        while (true) {
            int k = j + rotdist;
            if (k >= n) k -= n; 
            if (k == i) break;
            vec[j] = vec[k];
            j = k;
        }
        vec[j] = temp;
    }
}

//while
void rotate_while(std::vector<int>& vec, int rotdist) {
    int n = vec.size();
    if (rotdist >= n) rotdist = rotdist % n;
    if (rotdist == 0) return;

    int cycles = gcd(n, rotdist);
    for (int i = 0; i < cycles; ++i) {
        int temp = vec[i];
        int j = i;
        while (true) {
            int k = j + rotdist;
            while (k >= n) { 
                k -= n;
            }
            if (k == i) break;
            vec[j] = vec[k];
            j = k;
        }
        vec[j] = temp;
    }
}

int main() {
    const int n = 10000000;
    const int rotdist = 3721;
    const int repetitions = 10;

    // --- Benchmark Modulo ---
    {
        std::vector<int> vec(n);
        std::iota(vec.begin(), vec.end(), 0);

        auto start = std::chrono::high_resolution_clock::now();
        for (int r = 0; r < repetitions; ++r) {
            rotate_modulo(vec, rotdist);
        }
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;
        std::cout << "Modulo (%) approach time:  " << duration.count() << " ms\n";
    }

    // --- Benchmark If ---
    {
        std::vector<int> vec(n);
        std::iota(vec.begin(), vec.end(), 0);

        auto start = std::chrono::high_resolution_clock::now();
        for (int r = 0; r < repetitions; ++r) {
            rotate_if(vec, rotdist);
        }
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;
        std::cout << "If-statement approach time:  " << duration.count() << " ms\n";
    }

    // --- Benchmark While ---
    {
        std::vector<int> vec(n);
        std::iota(vec.begin(), vec.end(), 0);

        auto start = std::chrono::high_resolution_clock::now();
        for (int r = 0; r < repetitions; ++r) {
            rotate_while(vec, rotdist);
        }
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;
        std::cout << "While-loop approach time:   " << duration.count() << " ms\n";
    }

    return 0;
}
