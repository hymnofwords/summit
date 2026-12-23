// Weight of a mask, contest version: two tables of 2^20 entries, one for each half of the mask.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n, q;
    scanf("%d", &n);
    vector<ll> w(40, 0);
    for (int i = 0; i < n; ++i) scanf("%lld", &w[i]);
    // [region snippet]
    // low[m] = weight of the items 0..19 in m; high[m] = weight of the items 20..39 in m.
    // Each entry comes from the entry with its lowest bit removed: one addition.
    vector<ll> low(1 << 20, 0), high(1 << 20, 0);
    for (int m = 1; m < (1 << 20); ++m) {
        int b = __builtin_ctz(m);
        low[m] = low[m & (m - 1)] + w[b];
        high[m] = high[m & (m - 1)] + w[20 + b];
    }
    // [endregion]
    scanf("%d", &q);
    while (q--) {
        ll mask;
        scanf("%lld", &mask);
        printf("%lld\n", low[mask & ((1 << 20) - 1)] + high[mask >> 20]);
    }
}
