#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int u = r.get(1, 7);
    std::cout << u << ' ' << r.get(1, (1 << u) - 1) << ' ' << r.get(1, (1 << u) - 1) << '\n';
}
