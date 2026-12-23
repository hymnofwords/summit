// Random larger tests for "Teams with a captain": n up to 2 * 10^5.
#include <cstdio>
#include <cstdlib>
#include <random>

int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    auto pick = [&](int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); };
    int t = pick(1, 5);
    std::printf("%d\n", t);
    for (int i = 0; i < t; i++) std::printf("%d %d\n", pick(1, 200000), pick(1, 2));
    return 0;
}
