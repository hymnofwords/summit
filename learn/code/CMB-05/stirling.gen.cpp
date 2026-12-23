#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    std::cout << r.get(0, 300) << ' ' << r.get(0, 7) << '\n';
}
