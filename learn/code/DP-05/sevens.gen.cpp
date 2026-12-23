#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    std::cout << r.bound() << ' ' << r.get(0, 4) << '\n';
}
