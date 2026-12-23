#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 rng(std::stoul(argv[1]));
    int n = 1 + rng() % 11, m = rng() % 12;
    std::cout << n << ' ' << m << '\n';
    for (int i = 0; i < n; ++i) std::cout << rng() % 20 << ' ';
    std::cout << '\n';
    while (m--) { int l = 1 + rng() % n, r = 1 + rng() % n; if (l > r) std::swap(l, r); std::cout << l << ' ' << r << ' ' << 1 + rng() % 15 << '\n'; }
}
