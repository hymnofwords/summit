// Random tests for "From 1 to n by doubling and adding one": n up to 5000, often near a power of two.
#include <cstdio>
#include <cstdlib>
#include <random>

int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    auto pick = [&](int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); };
    int n = pick(0, 1) ? pick(1, 5000) : (1 << pick(0, 12)) + pick(-1, 1);
    if (n < 1) n = 1;
    std::printf("%d\n", n);
    return 0;
}
