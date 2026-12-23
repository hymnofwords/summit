// Generator for "Blinking lights": small cases for counting, huge cases for overflow.
#include <cstdio>
#include <cstdlib>
#include <random>
int main(int, char** argv) {
    std::mt19937_64 rng(std::atoi(argv[1]));
    const unsigned long long BIG = 1000000000000000000ULL;
    int t = rng() % 5 + 1;
    std::printf("%d\n", t);
    for (int c = 0; c < t; c++) {
        unsigned long long a, b, n;
        int mode = rng() % 4;
        if (mode == 0) { a = rng() % 30 + 1; b = rng() % 30 + 1; n = rng() % 3000 + 1; }
        else if (mode == 1) { a = rng() % BIG + 1; b = rng() % BIG + 1; n = rng() % BIG + 1; }
        else if (mode == 2) { a = rng() % 1000000 + 1; b = a * (rng() % 1000 + 1); n = rng() % BIG + 1; }
        else { a = rng() % 2000000000 + 1; b = rng() % 2000000000 + 1; n = BIG - rng() % 1000; }
        std::printf("%llu %llu %llu\n", a, b, n);
    }
}
