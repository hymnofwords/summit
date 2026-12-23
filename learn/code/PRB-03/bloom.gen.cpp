#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(0, 20);
    std::cout << r.get(1, 100) << ' ' << r.get(1, 8) << ' ' << n << '\n';
    while (n--) std::cout << r.get(0, 1000000000) << ' ';
    std::cout << '\n';
}
