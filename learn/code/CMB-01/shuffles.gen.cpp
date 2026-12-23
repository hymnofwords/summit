// Random small tests for "Playlist shuffles" (n <= 8, for the next_permutation brute force).
#include <cstdio>
#include <cstdlib>
#include <random>

int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    auto pick = [&](int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); };
    int t = pick(1, 3);
    std::printf("%d\n", t);
    for (int i = 0; i < t; i++) { int n = pick(1, 8); std::printf("%d %d\n", n, pick(0, n)); }
    return 0;
}
