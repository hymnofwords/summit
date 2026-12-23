#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int k = r.get(1, 5);
    std::cout << k << '\n';
    for (int i = 0; i < k; ++i) std::cout << r.get(-4, 4) << ' ';
    std::cout << '\n';
}
