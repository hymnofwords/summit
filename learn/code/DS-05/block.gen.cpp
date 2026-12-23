#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7919 + 13);
    int mode = rng() % 3, n = 1 + rng() % 7, m = 1 + rng() % 7;
    int k = 1 + rng() % min(n, m);
    long long span = mode == 0 ? 3 : mode == 1 ? 20 : 1000000000;
    printf("%d %d %d\n", n, m, k);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            long long v = (long long)(rng() % (2 * span + 1)) - span;
            if (mode == 2 && rng() % 2) v = -v;
            printf(j ? " %lld" : "%lld", v);
        }
        printf("\n");
    }
}
