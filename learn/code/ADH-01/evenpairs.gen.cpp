// Random tests for "Even-sum pairs": all even, all odd, or mixed; small or large values.
#include <cstdio>
#include <cstdlib>
#include <random>

int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    auto pick = [&](long long lo, long long hi) { return std::uniform_int_distribution<long long>(lo, hi)(rng); };
    int n = (int)pick(1, 80);
    int mode = (int)pick(0, 3);
    std::printf("%d\n", n);
    for (int i = 0; i < n; i++) {
        long long x = pick(1, mode == 3 ? 1000000000 : 20);
        if (mode == 0 && x % 2) x++;                 // all even
        if (mode == 1 && x % 2 == 0) x--;            // all odd
        if (x < 1) x = 1;
        std::printf("%lld%c", x, i + 1 < n ? ' ' : '\n');
    }
    return 0;
}
