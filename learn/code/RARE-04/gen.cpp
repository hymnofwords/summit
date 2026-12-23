#include <iostream>
#include <random>
#include <string>

int main(int, char** argv) {
    std::mt19937 rng((unsigned)std::stoull(argv[1]));
    int sites = 1 + (int)(rng() % 7), m = (int)(rng() % 13), colours = 1 + (int)(rng() % 6);
    std::cout << sites << ' ' << m << '\n';
    for (int i = 0; i < m; ++i)
        std::cout << rng() % sites << ' ' << rng() % sites << ' ' << rng() % colours << '\n';
}
