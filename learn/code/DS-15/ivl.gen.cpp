#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long q = r.get(1, 50), top = r.get(1, 25);
    std::cout << q << '\n';
    for (int i = 0; i < q; ++i) {
        long long c = r.get(1, 4), lo = r.get(-top, top), hi = lo + r.get(0, r.get(0, 1) ? 3 : top);
        std::cout << c << ' ' << lo << ' ' << hi << '\n';
    }
}
