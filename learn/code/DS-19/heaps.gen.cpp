#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int k = r.get(1, 5), q = r.get(1, 80), top = r.get(0, 1) ? 5 : 1000000000;
    std::cout << k << ' ' << q << '\n';
    while (q--) {
        int type = r.get(1, 8), h = r.get(0, k - 1);
        if (type > 5) type = type == 8 ? 2 : 1;
        std::cout << type << ' ' << h;
        if (type == 1) std::cout << ' ' << r.get(0, top);
        if (type == 3) std::cout << ' ' << r.get(0, k - 1);
        if (type == 4) std::cout << ' ' << r.get(0, 100);
        std::cout << '\n';
    }
}
