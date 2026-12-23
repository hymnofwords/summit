#include <vector>
#include "gen.hpp"
// A sequence from a random rule of order d, with at least 2d terms, so the shortest rule is unique.
int main(int, char** argv) {
    rng.seed(std::atoi(argv[1]));
    int d = pick(0, 8), n = 2 * d + pick(0, 5);
    std::vector<int> c(d), s(n);
    for (int& v : c) v = coeff();
    for (int i = 0; i < n; ++i) {
        if (i < d) s[i] = coeff();
        else
            for (int j = 0; j < d; ++j) s[i] = static_cast<int>((s[i] + 1LL * c[j] * s[i - 1 - j]) % 998244353);
    }
    std::cout << n << '\n';
    for (int v : s) std::cout << v << ' ';
    std::cout << '\n';
}
