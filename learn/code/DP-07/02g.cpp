#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 rng(std::stoul(argv[1]));
    int n = 1 + rng() % 25;
    std::cout << n << ' ' << rng() % 8 << '\n';
    for (int i = 0; i < n; ++i) std::cout << 1 + rng() % 15 << ' ' << 1 + rng() % 20 << '\n';
}
