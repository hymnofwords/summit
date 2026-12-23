#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(0, 40), lo = r.get(-4, 2), hi = lo + r.get(0, 6);
    std::cout << n << ' ' << r.get(lo, hi) << ' ' << r.get(lo, hi) << ' ' << lo << ' ' << hi << '\n';
}
