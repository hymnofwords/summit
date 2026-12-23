// Subarrays with gcd above 1, contest version: sparse table of gcds and a binary search for each left end.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n);
    for (auto& x : a) scanf("%lld", &x);
    // [region snippet]
    int levels = 1;
    while ((1 << levels) <= n) ++levels;
    vector<vector<ll>> sp(levels, vector<ll>(n));
    sp[0] = a;
    for (int k = 1; k < levels; ++k)
        for (int i = 0; i + (1 << k) <= n; ++i) sp[k][i] = __gcd(sp[k - 1][i], sp[k - 1][i + (1 << (k - 1))]);
    auto gcdOf = [&](int l, int r) {                       // gcd of a[l..r], the two halves may overlap
        int k = 31 - __builtin_clz(r - l + 1);
        return __gcd(sp[k][l], sp[k][r - (1 << k) + 1]);
    };
    ll total = 0;
    for (int l = 0; l < n; ++l) {
        int lo = l, hi = n;                                // first r where gcd(l..r) == 1, or n if there is none
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (gcdOf(l, mid) == 1) hi = mid; else lo = mid + 1;
        }
        total += lo - l;                                   // the right ends l .. lo-1 keep gcd above 1
    }
    // [endregion]
    printf("%lld\n", total);
}
