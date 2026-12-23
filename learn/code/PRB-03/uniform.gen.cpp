#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    std::cout << r.get(2, 16) << ' ' << r.get(1, 3) << '\n';
}
