#include <iostream>

long long random(int l, int u, int s){
    long long i = s * 37223;
    i = i % 1229;
    i *= 97711;
    i = i % (u - l);
    return i + l;
}

unsigned long long next_u64(unsigned long long& state) {
    state += 0x9e3779b97f4a7c15ULL;
    unsigned long long z = state;
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}

long long random_range(long long l, long long u, unsigned long long& state) {
    if (u <= l) {
        return l;
    }
    unsigned long long span = static_cast<unsigned long long>(u - l);
    return l + static_cast<long long>(next_u64(state) % span);
}

int main() {

    std::cout << "NONRANDOM SORT----------------------\na = [";
    for (int i = 0; i < 1000; i++) {
        long long r = random(10, 1000, random(0, 1000, i));
        std::cout << r;
        if (i != 1000) {
            std::cout << ", ";
        }
    }
    std::cout << "]\nb = [";
    for (int i = 0; i < 1000; i++) {
        std::cout << i << ", ";
    }
    std::cout << "]\n";


    std::cout << "\nRANDOM SORT----------------------\na = [";

    unsigned long long state = 123456789ULL;

    std::cout << "c = [";
    for (int i = 0; i < 1000; i++) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << random_range(10, 1000, state);
    }

    std::cout << "]\nd = [";
    for (int i = 1000; i < 2000; i++) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << i;
    }
    std::cout << "]\n";

    return 0;
}

