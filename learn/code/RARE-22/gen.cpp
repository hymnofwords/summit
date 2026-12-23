#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
int main(int, char** argv) {
    std::mt19937 rng(static_cast<unsigned>(std::atoi(argv[1])));
    auto pick = [&](int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); };
    int n = pick(0, 4) ? pick(1, 12) : pick(60, 200), q = pick(1, 12), kinds = pick(1, 6);
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << pick(1, kinds) * 7 - 20 << ' ';
    std::cout << '\n';
    while (q--) {
        int a = pick(1, n), b = pick(1, n), c = pick(1, n), d = pick(1, n);
        std::cout << std::min(a, b) << ' ' << std::max(a, b) << ' ' << std::min(c, d) << ' ' << std::max(c, d) << '\n';
    }
}
