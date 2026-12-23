#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int R = 2, C = r.get(2, 3);
    if (r.get(0, 1)) std::swap(R, C);
    std::vector<int> b(R * C);
    std::iota(b.begin(), b.end(), 0);
    std::shuffle(b.begin(), b.end(), r.g);
    std::cout << R << ' ' << C << '\n';
    for (int x : b) std::cout << x << ' ';
    std::cout << '\n';
}
