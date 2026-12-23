#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 4259 + 23);
    int mode = rng() % 3, n = 1 + rng() % 14;
    long long span = mode == 0 ? 1 : mode == 1 ? 4 : 1000000000;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        long long v = (long long)(rng() % (2 * span + 1)) - span;
        if (mode == 2 && rng() % 2) v = (i % 2 ? -1 : 1) * 1000000000LL;
        printf(i ? " %lld" : "%lld", v);
    }
    printf("\n");
}
