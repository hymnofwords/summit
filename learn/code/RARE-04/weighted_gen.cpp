#include <iostream>
#include <random>
#include <string>

int main(int, char** argv) {
    std::mt19937 rng((unsigned)std::stoull(argv[1]));
    int sites = 2 + (int)(rng() % 6), m = (int)(rng() % 12), colours = 1 + (int)(rng() % 6);
    std::cout << sites << ' ' << m << '\n';
    for (int i = 0; i < m; ++i)
        std::cout << rng() % sites << ' ' << rng() % sites << ' ' << rng() % colours << '\n';
    int top = rng() % 2 ? 4 : 1000000000;
    for (int i = 0; i < m; ++i) std::cout << (long long)(rng() % (2U * top + 1)) - top << '\n';
}
