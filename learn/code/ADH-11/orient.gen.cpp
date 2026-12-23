#include <cstdlib>
#include <iostream>
#include <random>
int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    int n = 1 + rng() % 8, m = rng() % 13;
    std::cout << n << ' ' << m << '\n';
    for (int i = 0; i < m; ++i) std::cout << 1 + rng() % n << ' ' << 1 + rng() % n << '\n';
}
