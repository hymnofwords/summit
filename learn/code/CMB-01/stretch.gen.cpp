// Random tests for "A multiple-of-n stretch": small n, values small, negative, or near the limits.
#include <cstdio>
#include <cstdlib>
#include <random>

int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    auto pick = [&](long long lo, long long hi) { return std::uniform_int_distribution<long long>(lo, hi)(rng); };
    int n = (int)pick(1, 60);
    int mode = (int)pick(0, 2);
    std::printf("%d\n", n);
    for (int i = 0; i < n; i++) {
        long long x = mode == 0 ? pick(1, 3) : mode == 1 ? pick(-1000000000, 1000000000) : pick(-5, 5) * n + 1;
        std::printf("%lld%c", x, i + 1 < n ? ' ' : '\n');
    }
    return 0;
}
