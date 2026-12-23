#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 9), q = r.get(1, 80);
    std::cout << n << ' ' << q << '\n';
    while (q--) {
        int type = r.get(1, 8);
        if (type > 5) type = type < 8 ? 1 : 5;
        int u = r.get(1, n);
        int v = type == 4 ? r.get(-20, 20) : type == 3 ? 0 : r.get(1, n);
        std::cout << type << ' ' << u << ' ' << v << '\n';
    }
}
