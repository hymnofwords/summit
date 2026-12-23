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
    int m;
    cin >> m;
    Poly xs(m), ys(m);
    for (ll& x : xs) cin >> x;
    for (ll& x : ys) cin >> x;
    vector<Poly> a(m, Poly(m + 1));
    for (int i = 0; i < m; ++i) {
        ll p = 1;
        for (int j = 0; j < m; ++j, p = p * xs[i] % MOD) a[i][j] = p;
        a[i][m] = ys[i];
    }
    for (int c = 0; c < m; ++c) {
        int p = c;
        while (!a[p][c]) ++p;
        swap(a[c], a[p]);
        ll v = power(a[c][c], MOD - 2);
        for (ll& e : a[c]) e = e * v % MOD;
        for (int r = 0; r < m; ++r) {
            if (r == c || !a[r][c]) continue;
            ll t = a[r][c];
            for (int j = c; j <= m; ++j) a[r][j] = (a[r][j] - t * a[c][j] % MOD + MOD) % MOD;
        }
    }
    for (int i = 0; i < m; ++i) cout << a[i][m] << " ";
    cout << "\n";
}
