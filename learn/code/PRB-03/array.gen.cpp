#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 14), top = r.get(1, 5);
    std::cout << n << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(1, top) << ' ';
    std::cout << '\n';
}
