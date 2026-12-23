#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll fmod_(ll x, ll m) { return ((x % m) + m) % m; }
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n);
    for (auto& x : a) scanf("%lld", &x);
    ll d1 = 0;
    for (int i = 1; i < n && !d1; ++i) d1 = llabs(a[i] - a[0]);
    if (!d1) { puts("0"); return 0; }
    ll best = 1;
    for (ll m = 1; m * m <= d1; ++m)
        if (d1 % m == 0)
            for (ll c : {m, d1 / m}) {
                bool ok = true;
                for (int i = 0; i < n; ++i) ok = ok && fmod_(a[i], c) == fmod_(a[0], c);
                if (ok) best = max(best, c);
            }
    printf("%lld\n", best);
}
