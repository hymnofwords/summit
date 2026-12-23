// Random queries for modcomb: n up to 2000, k from -2 to n + 2.
#include <cstdio>
#include <cstdlib>
#include <random>

int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    auto pick = [&](int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); };
    int q = pick(1, 50);
    std::printf("%d\n", q);
    for (int i = 0; i < q; i++) { int n = pick(0, 2000); std::printf("%d %d\n", n, pick(-2, n + 2)); }
    return 0;
}
