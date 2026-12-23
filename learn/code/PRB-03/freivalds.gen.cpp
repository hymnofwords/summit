#include <iostream>
#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(1, 5);
    std::vector<long long> a(n * n), b(n * n), c(n * n, 0);
    for (auto* m : {&a, &b})
        for (long long& v : *m) v = r.get(0, 1) ? r.get(0, 9) : 2147483646 - r.get(0, 9);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            for (int k = 0; k < n; ++k) c[i * n + j] = (c[i * n + j] + a[i * n + k] * b[k * n + j]) % 2147483647;
    if (r.get(0, 1)) {
        long long& cell = c[r.get(0, n * n - 1)];
        cell = (cell + r.get(1, 3)) % 2147483647;
    }
    std::cout << n << '\n';
    for (auto* m : {&a, &b, &c}) {
        for (long long v : *m) std::cout << v << ' ';
        std::cout << '\n';
    }
}
