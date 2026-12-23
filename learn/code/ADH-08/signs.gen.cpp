#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 12), all = n * (n + 1) / 2;
    std::cout << n << ' ' << r.get(-all - 3, all + 3) << '\n';
}
