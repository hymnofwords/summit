#include <iostream>
#include <random>
#include <string>

int main(int, char** argv) {
    std::mt19937 rng((unsigned)std::stoull(argv[1]));
    int l = 1 + (int)(rng() % 8), r = 1 + (int)(rng() % 8), m = (int)(rng() % 20);
    std::cout << l << ' ' << r << ' ' << m << '\n';
    for (int i = 0; i < m; ++i) std::cout << rng() % l << ' ' << rng() % r << '\n';
}
