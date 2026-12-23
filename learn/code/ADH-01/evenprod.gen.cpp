// Random tests for "Even product stretches": mostly odd, mostly even, or mixed.
#include <cstdio>
#include <cstdlib>
#include <random>

int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    auto pick = [&](long long lo, long long hi) { return std::uniform_int_distribution<long long>(lo, hi)(rng); };
    int n = (int)pick(1, 80);
    int evenChance = (int)pick(0, 4) * 25;          // 0%, 25%, 50%, 75% or 100% even
    std::printf("%d\n", n);
    for (int i = 0; i < n; i++) {
        long long x = pick(1, 500000000) * 2 - (pick(1, 100) <= evenChance ? 0 : 1);
        std::printf("%lld%c", x, i + 1 < n ? ' ' : '\n');
    }
    return 0;
}
