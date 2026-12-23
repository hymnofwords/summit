#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 10);
    std::cout << n << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(0, 100) << ' ';
    std::cout << '\n';
}
