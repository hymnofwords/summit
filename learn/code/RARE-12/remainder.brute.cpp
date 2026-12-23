#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Poly = vector<ll>;
const ll MOD = 998244353;
ll power(ll b, ll e) {
    ll r = 1;
    for (; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}
int main() {
    int n, m;
    cin >> n >> m;
    Poly a(n), b(m), q(max(0, n - m + 1));
    for (ll& x : a) cin >> x;
    for (ll& x : b) cin >> x;
    ll lead = power(b[m - 1], MOD - 2);
    for (int i = n - m; i >= 0; --i) {
        q[i] = a[i + m - 1] * lead % MOD;
        for (int j = 0; j < m; ++j) a[i + j] = (a[i + j] - q[i] * b[j] % MOD + MOD) % MOD;
    }
    for (ll x : q) cout << x << " ";
    cout << "\n";
    for (int i = 0; i < m - 1; ++i) cout << (i < n ? a[i] : 0) << " ";
    cout << "\n";
}
