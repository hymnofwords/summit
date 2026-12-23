#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<ll> a(n), b(n);
    for (ll& x : a) scanf("%lld", &x);
    for (ll& x : b) scanf("%lld", &x);
    ll best = LLONG_MAX;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (__builtin_popcount(mask) != k) continue;
        ll s = 0;
        for (int i = 0; i < n; ++i) s += (mask >> i & 1) ? a[i] : b[i];
        best = min(best, s);
    }
    printf("%lld\n", best);
}
