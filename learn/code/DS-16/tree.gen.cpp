#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 9), q = r.get(1, 8), k = r.get(1, n), shape = r.get(0, 2);
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(0, k - 1) << ' ';
    std::cout << '\n';
    for (int v = 2; v <= n; ++v)
        std::cout << (shape == 0 ? v - 1 : shape == 1 ? 1 : r.get(1, v - 1)) << ' ' << v << '\n';
    for (int i = 0; i < q; ++i) std::cout << r.get(1, n) << ' ' << r.get(1, n) << '\n';
}
