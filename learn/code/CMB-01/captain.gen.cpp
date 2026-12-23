// Random small tests for "Teams with a captain" (n <= 16 for the bitmask brute force).
#include <cstdio>
#include <cstdlib>
#include <random>

int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    auto pick = [&](int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); };
    int t = pick(1, 4);
    std::printf("%d\n", t);
    for (int i = 0; i < t; i++) std::printf("%d %d\n", pick(1, 16), pick(1, 2));
    return 0;
}
