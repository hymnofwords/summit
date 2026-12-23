#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long D = r.get(1, 13);
    std::cout << r.bound() << ' ' << D << ' ' << r.get(0, D - 1) << '\n';
}
