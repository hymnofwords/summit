#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 32452843 + 1);
    int mode = rng() % 4, n = 1 + rng() % 6, q = 1 + rng() % 4;
    long long M = mode == 0 ? 1 + rng() % 12 : mode == 1 ? 1000000000 : 1 + rng() % 1000000000;
    printf("%lld %d %d\n", M, n, q);
    auto draw = [&]() -> long long {
        if (mode <= 1) return (long long)(rng() % 61) - 30;
        return (long long)(rng() % 2000000000000000001ULL) - 1000000000000000000LL;
    };
    for (int i = 0; i < n; ++i) printf("%lld%c", draw(), i + 1 < n ? ' ' : '\n');
    for (int i = 0; i < q; ++i) printf("%lld\n", draw());
}
