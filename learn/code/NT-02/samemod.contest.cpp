// Same remainder, contest version: gcd of neighbouring differences.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n);
    for (auto& x : a) scanf("%lld", &x);
    // [region snippet]
    ll g = 0;
    for (int i = 1; i < n; ++i) g = __gcd(g, llabs(a[i] - a[i - 1]));
    // [endregion]
    printf("%lld\n", g);
}
