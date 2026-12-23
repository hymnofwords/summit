#include <algorithm>
#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    long long a = r.bound(), b = r.get(0, 5) ? r.bound() : a;
    if (a > b) std::swap(a, b);
    std::cout << a << ' ' << b << ' ' << r.get(0, 3) << '\n';
}
