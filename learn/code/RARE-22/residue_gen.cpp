#include <cstdlib>
#include <iostream>
#include <random>
int main(int, char** argv) {
    std::mt19937 rng(static_cast<unsigned>(std::atoi(argv[1])));
    auto pick = [&](int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); };
    int n = pick(0, 3) ? pick(1, 300) : 64 * pick(1, 4), q = pick(5, 60);
    int limit = pick(0, 1) ? 64 : pick(1, 64);
    std::cout << n << ' ' << q << ' ' << limit << '\n';
    while (q--) {
        if (pick(0, 2)) std::cout << "1 " << pick(0, n - 1) << '\n';
        else {
            int k = pick(0, 2) ? pick(1, 8) : pick(1, 130);
            std::cout << "2 " << k << ' ' << pick(0, k - 1) << '\n';
        }
    }
}
