#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 8);
    std::vector<int> p(n);
    std::iota(p.begin(), p.end(), 1);
    std::shuffle(p.begin(), p.end(), r.g);
    long long k = r.get(0, 1) ? r.get(0, 30) : 1000000000000000000LL - r.get(0, 1000);
    std::cout << n << ' ' << k << '\n';
    for (int x : p) std::cout << x << ' ';
    std::cout << '\n';
}
