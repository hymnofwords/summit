#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    std::cout << r.get(1, 12) << ' ' << r.get(5, 100) << '\n';
}
