#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 7);
    std::vector<int> q(n);
    std::iota(q.begin(), q.end(), 0);
    std::shuffle(q.begin(), q.end(), r.g);
    std::vector<int> p(n);
    for (int i = 0; i < n; ++i) p[i] = q[q[i]];          // has a root by construction
    if (r.get(0, 1)) p = q;                              // and sometimes may not
    std::cout << n << '\n';
    for (int x : p) std::cout << x + 1 << ' ';
    std::cout << '\n';
}
