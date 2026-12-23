#include <algorithm>
#include <cstdio>
#include <numeric>
#include <vector>
// Distribution of the number of fixed points over every permutation of 5 items.
int main() {
    int n = 5;
    std::vector<int> p(n), count(n + 1, 0);
    std::iota(p.begin(), p.end(), 0);
    int perms = 0;
    do {
        int f = 0;
        for (int i = 0; i < n; ++i) f += p[i] == i;
        ++count[f];
        ++perms;
    } while (std::next_permutation(p.begin(), p.end()));
    std::printf("| Fixed points x | Permutations | x times count | x squared times count |\n|---:|---:|---:|---:|\n");
    int m1 = 0, m2 = 0;
    for (int x = 0; x <= n; ++x) {
        m1 += x * count[x];
        m2 += x * x * count[x];
        std::printf("| %d | %d | %d | %d |\n", x, count[x], x * count[x], x * x * count[x]);
    }
    int atleast3 = count[3] + count[4] + count[5];
    std::printf("| **total** | %d | %d | %d |\n", perms, m1, m2);
    std::printf("\nE[X] = %d/%d = %g, E[X^2] = %d/%d = %g, Var = %g.\n", m1, perms, 1.0 * m1 / perms, m2, perms, 1.0 * m2 / perms,
                1.0 * m2 / perms - (1.0 * m1 / perms) * (1.0 * m1 / perms));
    std::printf("\nChance of 3 or more: %d/%d = %.4f. Markov says at most 1/3 = %.4f. Chebyshev says at most 1/4 = %.4f.\n",
                atleast3, perms, 1.0 * atleast3 / perms, 1.0 / 3, 1.0 / 4);
}
