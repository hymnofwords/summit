#include <iostream>
#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int m = r.get(1, 4), n = 0;
    std::vector<int> c(m);
    for (int& x : c) n += x = r.get(1, 3);
    std::cout << m << ' ' << r.get(0, n) << '\n';
    for (int x : c) std::cout << x << ' ';
    std::cout << '\n';
}
