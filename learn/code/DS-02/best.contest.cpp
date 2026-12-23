#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n), f(n), g(n);                      // f: best stretch ending at i, g: best stretch starting at i
    for (ll& x : a) scanf("%lld", &x);
    f[0] = a[0];
    for (int i = 1; i < n; ++i) f[i] = max(a[i], f[i - 1] + a[i]);
    g[n - 1] = a[n - 1];
    for (int i = n - 2; i >= 0; --i) g[i] = max(a[i], g[i + 1] + a[i]);
    ll best = *max_element(f.begin(), f.end());
    for (int i = 1; i + 1 < n; ++i) best = max(best, f[i - 1] + g[i + 1]);   // delete a[i]
    printf("%lld\n", best);
}
