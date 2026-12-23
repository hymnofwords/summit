#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 104729 + 11);
    int mode = rng() % 4, q = 1 + rng() % 6;
    long long M = mode == 0 ? 1 + rng() % 12 : mode == 1 ? 1000000007 : mode == 2 ? 998244353 : 1 + rng() % 1000000000;
    printf("%lld %d\n", M, q);
    for (int i = 0; i < q; ++i) printf("%d%c", (int)(rng() % 31), i + 1 < q ? ' ' : '\n');
}
