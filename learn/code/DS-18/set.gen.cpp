#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int q = r.get(1, 60), top = r.get(1, 20);
    std::cout << q << '\n';
    while (q--) {
        int type = r.get(1, 8);
        if (type > 5) type = 1;
        std::cout << type << ' ' << (type <= 3 ? r.get(-top, top) : r.get(0, 20)) << '\n';
    }
}
