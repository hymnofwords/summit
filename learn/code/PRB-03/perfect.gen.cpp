#include <iostream>
#include <set>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(0, 15), q = r.get(1, 15), top = r.get(20, 1000);
    std::set<int> keys;
    while (static_cast<int>(keys.size()) < n) keys.insert(r.get(0, top));
    std::cout << n << ' ' << q << '\n';
    for (int x : keys) std::cout << x << ' ';
    std::cout << '\n';
    while (q--) std::cout << r.get(0, top) << ' ';
    std::cout << '\n';
}
