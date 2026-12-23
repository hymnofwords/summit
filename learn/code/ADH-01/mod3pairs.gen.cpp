// Random tests for "Pairs with a sum divisible by 3": sometimes one remainder is missing.
#include <cstdio>
#include <cstdlib>
#include <random>

int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    auto pick = [&](long long lo, long long hi) { return std::uniform_int_distribution<long long>(lo, hi)(rng); };
    int n = (int)pick(1, 80);
    int banned = (int)pick(-1, 2);                   // -1: all remainders allowed
    bool big = pick(0, 1);
    std::printf("%d\n", n);
    for (int i = 0; i < n; i++) {
        long long x;
        do x = pick(1, big ? 1000000000 : 12); while (x % 3 == banned);
        std::printf("%lld%c", x, i + 1 < n ? ' ' : '\n');
    }
    return 0;
}
