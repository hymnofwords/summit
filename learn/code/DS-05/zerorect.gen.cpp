#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 9157 + 43);
    int mode = rng() % 3, n = 1 + rng() % 5, m = 1 + rng() % 5;
    long long span = mode == 0 ? 1 : mode == 1 ? 3 : 1000000000;
    printf("%d %d\n", n, m);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            long long v = (long long)(rng() % (2 * span + 1)) - span;
            if (mode == 2 && rng() % 2) v = ((i + j) % 2 ? -1 : 1) * span;
            printf(j ? " %lld" : "%lld", v);
        }
        printf("\n");
    }
}
