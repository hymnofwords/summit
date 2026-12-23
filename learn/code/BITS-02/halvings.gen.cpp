#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 104729 + 2);
    int n = 1 + rng() % 7, mode = rng() % 3;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        long long v;
        if (mode == 0) v = 1 + rng() % 64;
        else if (mode == 1) { int k = rng() % 60; v = (1LL << k) * (1 + 2 * (long long)(rng() % 4)); if (v > 1000000000000000000LL || v <= 0) v = 1LL << k; }
        else v = 1 + (long long)(rng() % 1000000000000000000ULL);
        printf("%lld%c", v, i + 1 < n ? ' ' : '\n');
    }
}
