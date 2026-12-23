#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int cap = r.get(1, 20), q = r.get(1, 30), adds = 0;
    std::cout << cap << ' ' << q << '\n';
    while (q--) {
        int type = r.get(1, 3);
        if (type == 1 && adds < 12) { ++adds; std::cout << 1 << ' ' << r.get(1, cap) << ' ' << r.get(0, 30) << '\n'; }
        else if (type == 2 && adds) std::cout << 2 << ' ' << r.get(0, adds - 1) << '\n';
        else std::cout << 3 << ' ' << r.get(0, cap) << '\n';
    }
}
