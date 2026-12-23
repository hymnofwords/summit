#include <algorithm>
#include <iostream>
#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = static_cast<int>(r.get(1, 10));
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) a[i] = i + 1;
    std::shuffle(a.begin(), a.end(), r.g);
    std::cout << n << '\n';
    for (int x : a) std::cout << x << ' ';
    std::cout << '\n';
}
