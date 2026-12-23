#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 9), q = r.get(1, 80);
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(-20, 20) << ' ';
    std::cout << '\n';
    while (q--) {
        int type = r.get(1, 8);
        if (type > 4) type = type < 7 ? 1 : 3;
        int u = r.get(1, n);
        std::cout << type << ' ' << u << ' ' << (type == 4 ? r.get(-20, 20) : r.get(1, n)) << '\n';
    }
}
