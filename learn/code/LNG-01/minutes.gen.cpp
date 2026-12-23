// Generator for "Practice log": small n, minutes 1..600, sometimes all equal.
#include <cstdio>
#include <cstdlib>
#include <random>
int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    int n = rng() % 12 + 1;
    bool same = rng() % 5 == 0;
    int base = rng() % 600 + 1;
    std::printf("%d\n", n);
    for (int i = 0; i < n; i++) std::printf("%d%c", same ? base : (int)(rng() % 600 + 1), i + 1 < n ? ' ' : '\n');
}
