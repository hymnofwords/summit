#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    std::cout << r.get(0, 5) << ' ' << r.get(0, 5) << ' ' << r.get(0, 5) << '\n';
}
