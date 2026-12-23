#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 6), lo = r.get(1, n), hi = r.get(lo, n + 1);
    std::cout << n << ' ' << lo << ' ' << hi << '\n';
}
