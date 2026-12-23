#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
ll power(ll b, ll e, ll p) {
    ll r = 1;
    for (b %= p; e > 0; e >>= 1, b = b * b % p)
        if (e & 1) r = r * b % p;
    return r;
}
// rank of an integer matrix modulo a prime p: the number of pivots that elimination finds
int rankOf(vector<vector<ll>> a, ll p) {
    int rows = a.size(), cols = a[0].size(), r = 0;
    for (int c = 0; c < cols && r < rows; ++c) {
        int sel = r;
        while (sel < rows && a[sel][c] % p == 0) ++sel;
        if (sel == rows) continue;
        swap(a[sel], a[r]);
        ll inv = power(a[r][c], p - 2, p);
        for (int i = r + 1; i < rows; ++i) {
            ll f = a[i][c] * inv % p;
            for (int j = c; j < cols; ++j) a[i][j] = ((a[i][j] - f * a[r][j]) % p + p) % p;
        }
        ++r;
    }
    return r;
}
// [endregion]
int main() {
    int n, m;
    ll p;
    cin >> n >> m >> p;
    vector<vector<ll>> a(n, vector<ll>(m));
    for (auto& row : a)
        for (ll& v : row) cin >> v;
    cout << rankOf(a, p) << "\n";
}
