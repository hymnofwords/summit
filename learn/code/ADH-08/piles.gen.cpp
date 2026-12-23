#include <iostream>
#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 5), share = r.get(0, 3);
    std::vector<int> p(n, 0);
    for (int i = 0; i < n * share; ++i) ++p[r.get(0, n - 1)];
    std::cout << n << '\n';
    for (int x : p) std::cout << x << ' ';
    std::cout << '\n';
}
