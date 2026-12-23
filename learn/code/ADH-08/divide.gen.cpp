#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    std::cout << (r.get(1, 100) <= 3 ? r.get(1, 5) : r.get(6, 60)) << '\n';
}
