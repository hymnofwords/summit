#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 10), q = r.get(1, 70), top = r.get(0, 1) ? 4 : 998244352;
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(0, top) << ' ' << r.get(0, top) << '\n';
    while (q--) {
        int type = r.get(1, 6);
        if (type > 4) type = type == 5 ? 1 : 4;
        int u = r.get(1, n), v = r.get(1, n);
        if (type == 3) std::cout << 3 << ' ' << u << ' ' << r.get(0, top) << ' ' << r.get(0, top) << '\n';
        else {
            std::cout << type << ' ' << u << ' ' << v;
            if (type == 4) std::cout << ' ' << r.get(0, top);
            std::cout << '\n';
        }
    }
}
