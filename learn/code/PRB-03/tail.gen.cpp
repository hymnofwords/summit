#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 14);
    std::cout << n << ' ' << r.get(0, 10) << ' ' << r.get(0, n + 1) << '\n';
}
