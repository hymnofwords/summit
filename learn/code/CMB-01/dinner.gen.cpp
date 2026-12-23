// Random small tests for "The round dinner".
#include <cstdio>
#include <cstdlib>
#include <random>

int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    auto pick = [&](int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); };
    int t = pick(1, 3);
    std::printf("%d\n", t);
    for (int i = 0; i < t; i++) std::printf("%d %d\n", pick(3, 8), pick(0, 1));
    return 0;
}
