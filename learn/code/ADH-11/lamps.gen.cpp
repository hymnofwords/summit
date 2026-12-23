#include <cstdlib>
#include <iostream>
#include <random>
int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    int n = 1 + rng() % 8, m = n == 1 ? 0 : rng() % 13;
    std::cout << n << ' ' << m << '\n';
    for (int i = 0; i < m; ++i) {
        int a = rng() % n, b = (a + 1 + rng() % (n - 1)) % n;
        std::cout << a + 1 << ' ' << b + 1 << '\n';
    }
    for (int i = 0; i < n; ++i) std::cout << rng() % 2;
    std::cout << '\n';
}
