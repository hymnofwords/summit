// Random small tests for "Door codes".
#include <cstdio>
#include <cstdlib>
#include <random>

int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    auto pick = [&](int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); };
    int t = pick(1, 5);
    std::printf("%d\n", t);
    for (int i = 0; i < t; i++) {
        int a = pick(1, 4), d = pick(0, 3);
        int lo = pick(1, 5), hi = pick(lo, 5);
        std::printf("%d %d %d %d\n", a, d, lo, hi);
    }
    return 0;
}
