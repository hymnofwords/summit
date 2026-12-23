#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(2, 30), top = r.get(1, 3) == 1 ? r.get(1, 8) : r.get(20, 1000);
    std::cout << n << '\n';
    for (int i = 0; i < n; ++i) std::cout << r.get(0, top) << ' ' << r.get(0, top) << '\n';
}
