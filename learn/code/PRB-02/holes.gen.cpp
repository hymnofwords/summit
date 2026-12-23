#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 7);
    std::vector<int> a(n);
    std::iota(a.begin(), a.end(), 1);
    std::shuffle(a.begin(), a.end(), r.g);
    int chance = r.get(0, 100);
    std::cout << n << '\n';
    for (int x : a) std::cout << (r.get(1, 100) <= chance ? 0 : x) << ' ';
    std::cout << '\n';
}
