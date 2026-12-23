#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 7), q = r.get(1, 70);
    std::cout << n << ' ' << q << '\n';
    while (q--) {
        int type = r.get(0, 7);
        std::cout << (type < 4 ? '+' : type < 6 ? '-' : '?') << ' ' << r.get(1, n) << ' ' << r.get(1, n) << '\n';
    }
}
