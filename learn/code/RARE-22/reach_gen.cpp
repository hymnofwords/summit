#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
int main(int, char** argv) {
    std::mt19937 rng(static_cast<unsigned>(std::atoi(argv[1])));
    auto pick = [&](int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); };
    int n = pick(0, 2) ? pick(2, 12) : pick(60, 200);
    int m = pick(0, 3 * n), words = pick(1, 3), span = pick(0, 1) ? 3 : n;
    std::cout << n << ' ' << m << ' ' << words << '\n';
    while (m--) {
        int u = pick(1, n - 1);
        std::cout << u << ' ' << pick(u + 1, std::min(n, u + span)) << '\n';
    }
}
