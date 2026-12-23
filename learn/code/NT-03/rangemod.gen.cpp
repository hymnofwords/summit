#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 15485863 + 9);
    int n = 1 + rng() % 8, q = 1 + rng() % 6, mode = rng() % 3;
    printf("%d %d\n", n, q);
    for (int i = 0; i < n; ++i) {
        long long v = mode == 0 ? rng() % 20 : mode == 1 ? 1000000000 + (long long)(rng() % 9) - 4 : (long long)(rng() % 1000000000000000001ULL);
        printf("%lld%c", v, i + 1 < n ? ' ' : '\n');
    }
    for (int i = 0; i < q; ++i) {
        int l = 1 + rng() % n, r = 1 + rng() % n;
        if (l > r) swap(l, r);
        printf("%d %d\n", l, r);
    }
}
