#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    std::cout << (1 << r.get(0, 6)) << '\n';
}
