#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int q = r.get(1, 30);
    std::cout << r.get(1, 5) << ' ' << q << '\n';
    while (q--) std::cout << "+-??"[r.get(0, 3)] << ' ' << (r.get(0, 5) ? r.get(0, 8) : 2147483646 - r.get(0, 2)) << '\n';
}
