#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int m = r.get(1, 5);
    std::cout << r.get(0, 20) << ' ' << m << '\n';
    for (int i = 0; i < m; ++i) std::cout << r.get(1, 6) << ' ' << r.get(0, 5) << '\n';
}
