#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 7);
    std::cout << n << ' ' << r.get(0, n - 1) << ' ' << r.get(0, n - 1) << '\n';
}
