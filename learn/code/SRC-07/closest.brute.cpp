#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    ll T;
    scanf("%d %lld", &n, &T);
    vector<ll> a(n);
    for (ll& x : a) scanf("%lld", &x);
    ll best = LLONG_MAX;
    for (int mask = 0; mask < (1 << n); ++mask) {
        ll s = 0;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) s += a[i];
        best = min(best, llabs(s - T));
    }
    printf("%lld\n", best);
}
