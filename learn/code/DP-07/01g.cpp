#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 rng(std::stoul(argv[1]));
    int n = 1 + rng() % 6, m = 1 + rng() % 6;
    std::cout << n << ' ' << m << ' ' << rng() % 6 << '\n';
    for (int i = 0; i < n; ++i) { for (int j = 0; j < m; ++j) std::cout << rng() % 20 << ' '; std::cout << '\n'; }
}
