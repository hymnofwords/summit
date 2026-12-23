#include <cstdlib>
#include <iostream>
#include <random>
int main(int, char** argv) {
    std::mt19937 rng(unsigned(std::atoi(argv[1])));
    int n = 1 + int(rng() % 10), m = int(rng() % (3 * n + 1));
    int s = 1 + int(rng() % n);
    std::cout << n << ' ' << m << ' ' << s << '\n';
    for (int i = 0; i < m; ++i) std::cout << 1 + rng() % n << ' ' << 1 + rng() % n << '\n';
}
