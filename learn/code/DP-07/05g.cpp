#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 rng(std::stoul(argv[1]));
    int n = 1 + rng() % 12;
    std::cout << n << '\n';
    for (int i = 0; i < n; ++i) std::cout << static_cast<int>(rng() % 13) - 6 << ' ' << static_cast<int>(rng() % 41) - 10 << '\n';
}
