#include <cstdio>
#include "cycles.hpp"
int main() {
    const int n = 4;
    Binom choose(n);
    std::vector<int> any(n + 1, 1);
    std::vector<long long> p = allowed_permutations(n, any);
    std::printf("| Vertices on cycles c | Choose them C(4,c) | Ways to cycle them c! | Forests hung on them c * 4^(3-c) | Functions |\n|---:|---:|---:|---:|---:|\n");
    long long total = 0;
    for (int c = 1; c <= n; ++c) {
        long long hang = c == n ? 1 : c * power(n, n - c - 1);
        long long row = choose(n, c) * p[c] * hang;
        total += row;
        std::printf("| %d | %lld | %lld | %lld | %lld |\n", c, choose(n, c), p[c], hang, row);
    }
    std::printf("\nThe rows add to %lld, which is 4^4 = %lld.\n", total, power(4, 4));
}
