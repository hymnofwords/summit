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
const ll MOD = 1000000007;
// Kirchhoff: build the Laplacian, delete the last row and column, take the determinant
ll spanningTrees(int n, const vector<pair<int, int>>& edges) {
    vector<vector<ll>> a(n - 1, vector<ll>(n - 1, 0));
    for (auto [u, v] : edges) {
        if (u == v) continue;                                   // a loop is in no tree
        if (u < n - 1) a[u][u] = (a[u][u] + 1) % MOD;
        if (v < n - 1) a[v][v] = (a[v][v] + 1) % MOD;
        if (u < n - 1 && v < n - 1) {
            a[u][v] = (a[u][v] + MOD - 1) % MOD;
            a[v][u] = (a[v][u] + MOD - 1) % MOD;
        }
    }
    ll det = 1;
    for (int c = 0; c < n - 1; ++c) {
        int sel = c;
        while (sel < n - 1 && a[sel][c] == 0) ++sel;
        if (sel == n - 1) return 0;                             // disconnected
        if (sel != c) swap(a[sel], a[c]), det = (MOD - det) % MOD;
        det = det * a[c][c] % MOD;
        ll inv = power(a[c][c], MOD - 2, MOD);
        for (int i = c + 1; i < n - 1; ++i) {
            ll f = a[i][c] * inv % MOD;
            for (int j = c; j < n - 1; ++j) a[i][j] = (a[i][j] - f * a[c][j] % MOD + MOD) % MOD;
        }
    }
    return det;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b;
    cout << spanningTrees(n, e) << "\n";
}
