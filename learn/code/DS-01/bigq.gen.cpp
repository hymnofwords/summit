#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 9973 + 5);
    int n = 1 + rng() % 12, q = 1 + rng() % 12;
    ll pool[8];
    for (ll& p : pool) p = rng() % 3 == 0 ? (ll)(rng() % 1000000000000000001ULL) : (ll)(rng() % 6);
    printf("%d %d\n", n, q);
    for (int i = 0; i < n; ++i) printf("%lld%c", pool[rng() % 8], i + 1 < n ? ' ' : '\n');
    for (int i = 0; i < q; ++i) printf("%lld%c", rng() % 4 ? pool[rng() % 8] : (ll)(rng() % 1000000000000000001ULL), i + 1 < q ? ' ' : '\n');
}
