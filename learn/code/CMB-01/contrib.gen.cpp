// Random tests for "Sum of all stretch totals": small n, values small or near the limits.
#include <cstdio>
#include <cstdlib>
#include <random>

int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    auto pick = [&](long long lo, long long hi) { return std::uniform_int_distribution<long long>(lo, hi)(rng); };
    int n = (int)pick(1, 300);
    int mode = (int)pick(0, 2);
    std::printf("%d\n", n);
    for (int i = 0; i < n; i++) {
        long long x = mode == 0 ? pick(-5, 5) : mode == 1 ? pick(-1000000000, 1000000000) : (pick(0, 1) ? 1000000000 : -1000000000);
        std::printf("%lld%c", x, i + 1 < n ? ' ' : '\n');
    }
    return 0;
}
