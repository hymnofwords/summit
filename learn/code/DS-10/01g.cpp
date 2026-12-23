#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 rng(std::stoul(argv[1]));
    int n = 1 + rng() % 20, q = 25;
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << (rng() % 4 ? '1' : '0');
    std::cout << '\n';
    while (q--) {
        if (rng() % 2) std::cout << 1 << ' ' << rng() % n << '\n';
        else { int l = rng() % n, r = rng() % n; if (l > r) std::swap(l, r); std::cout << 2 << ' ' << l << ' ' << r << '\n'; }
    }
}
