#include <iostream>
#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 4), m = r.get(1, 4), k = r.get(0, 9);
    std::vector<int> a(n), b(m);
    for (int& x : a) x = r.get(-3, 3);
    for (int& x : b) x = r.get(-3, 3);
    std::cout << n << ' ' << m << ' ' << k << '\n';
    for (int t = 0; t < k; ++t) {
        int i = r.get(1, n), j = r.get(1, m), v = a[i - 1] + b[j - 1];
        if (r.get(1, 100) <= 8) v += r.get(1, 3);
        std::cout << i << ' ' << j << ' ' << v << '\n';
    }
}
