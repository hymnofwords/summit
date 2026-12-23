#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// solve for the coefficients by Gaussian elimination, then evaluate
int main() {
    const ll M = 1000000007;
    int m;
    ll t;
    cin >> m >> t;
    vector<vector<ll>> a(m, vector<ll>(m + 1));
    for (int i = 0; i < m; ++i) {
        ll x, y, p = 1;
        cin >> x >> y;
        for (int j = 0; j < m; ++j) a[i][j] = p, p = p * x % M;
        a[i][m] = y;
    }
    auto inv = [&](ll b) {
        ll r = 1;
        for (ll e = M - 2; e; e >>= 1, b = b * b % M)
            if (e & 1) r = r * b % M;
        return r;
    };
    for (int c = 0; c < m; ++c) {
        int p = c;
        while (!a[p][c]) ++p;
        swap(a[p], a[c]);
        ll v = inv(a[c][c]);
        for (ll& e : a[c]) e = e * v % M;
        for (int r = 0; r < m; ++r)
            if (r != c) {
                ll f = a[r][c];
                for (int j = 0; j <= m; ++j) a[r][j] = (a[r][j] - f * a[c][j] % M + M) % M;
            }
    }
    ll value = 0, p = 1;
    for (int j = 0; j < m; ++j) value = (value + a[j][m] * p) % M, p = p * t % M;
    cout << value << "\n";
}
