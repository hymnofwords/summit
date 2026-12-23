#include <algorithm>
#include <cstdio>
#include <numeric>
#include <vector>
// Every permutation of 4 items: count cycles by length.
int main() {
    int n = 4;
    std::vector<int> p{0, 1, 2, 3};
    long long total[5] = {0};
    int perms = 0;
    do {
        std::vector<bool> seen(n, false);
        for (int s = 0; s < n; ++s) {
            int len = 0;
            for (int x = s; !seen[x]; x = p[x]) {
                seen[x] = true;
                ++len;
            }
            if (len) ++total[len];
        }
        ++perms;
    } while (std::next_permutation(p.begin(), p.end()));
    std::printf("| Length k | Cycles of that length, over all 24 permutations | Average per permutation | Items in them, on average |\n|---:|---:|---:|---:|\n");
    long long all = 0;
    for (int k = 1; k <= n; ++k) {
        all += total[k];
        std::printf("| %d | %lld | %lld/%d | %lld |\n", k, total[k], total[k], perms, k * total[k] / perms);
    }
    std::printf("\nAll cycles together: %lld/%d = %.6f, which is 1 + 1/2 + 1/3 + 1/4.\n", all, perms, static_cast<double>(all) / perms);
}
