#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 rng(std::stoul(argv[1]));
    int n = 1 + rng() % 25, q = 25, v = 1 + rng() % 8;
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << static_cast<int>(rng() % v) - 3 << ' ';
    std::cout << '\n';
    while (q--) { int l = rng() % n, r = rng() % n; if (l > r) std::swap(l, r); std::cout << l << ' ' << r << '\n'; }
}
