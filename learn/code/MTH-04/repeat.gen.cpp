#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    std::cout << r.get(1, r.get(0, 1) ? 50 : 5000) << ' ' << r.get(1, 9) << '\n';
}
