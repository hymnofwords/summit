#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    std::cout << r.get(1, r.get(0, 1) ? 1000 : 2000000000) << '\n';
}
