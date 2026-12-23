#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 12), top = r.get(1, 10);
    std::cout << n << ' ' << r.get(0, n - 1) << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(-top, top) << ' ';
    std::cout << '\n';
}
