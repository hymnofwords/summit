#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n);
    for (auto& x : a) scanf("%lld", &x);
    ll c = 0;
    for (int l = 0; l < n; ++l) {
        ll g = 0;
        for (int r = l; r < n; ++r) { g = __gcd(g, a[r]); c += g > 1; }
    }
    printf("%lld\n", c);
}
