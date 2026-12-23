#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 3331 + 7);
    int n = 1 + rng() % 14;
    int mode = rng() % 3;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        long long v = mode == 0 ? (long long)(rng() % 7) - 3 : mode == 1 ? (long long)(rng() % 5) - 2 : (long long)(rng() % 2000000001ULL) - 1000000000LL;
        printf("%lld%c", v, i + 1 < n ? ' ' : '\n');
    }
}
