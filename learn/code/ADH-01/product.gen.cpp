// Random tests for "The two biggest numbers": negatives, zeros, ties and extreme values.
#include <cstdio>
#include <cstdlib>
#include <random>

int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    auto pick = [&](long long lo, long long hi) { return std::uniform_int_distribution<long long>(lo, hi)(rng); };
    int n = (int)pick(2, 40);
    int mode = (int)pick(0, 3);
    std::printf("%d\n", n);
    for (int i = 0; i < n; i++) {
        long long x = mode == 0 ? pick(-3, 3)
                    : mode == 1 ? pick(-1000000000, 1000000000)
                    : mode == 2 ? pick(-1000000000, -999999990)
                    : (pick(0, 1) ? 1000000000 : -1000000000);
        std::printf("%lld%c", x, i + 1 < n ? ' ' : '\n');
    }
    return 0;
}
