#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int k = r.get(1, 5), target = r.get(0, 120), top = r.get(2, 20);
    std::cout << k << ' ' << target << '\n';
    for (int i = 0; i < k; ++i) std::cout << r.get(1, top) << ' ' << r.get(0, 9) << '\n';
}
