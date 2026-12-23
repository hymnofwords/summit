#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    std::cout << r.get(1, 6) << ' ' << r.get(1, 5) << '\n';
}
