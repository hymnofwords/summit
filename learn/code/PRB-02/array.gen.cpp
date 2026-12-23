#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 12), top = r.get(1, 6);
    std::cout << n << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(-top, top) << ' ';
    std::cout << '\n';
}
