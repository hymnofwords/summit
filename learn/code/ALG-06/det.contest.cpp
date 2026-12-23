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
// determinant by elimination: swapping rows flips the sign, adding a multiple of a row changes nothing
ll determinant(vector<vector<ll>> a) {
    int n = a.size();
    ll det = 1;
    for (int c = 0; c < n; ++c) {
        int sel = c;
        while (sel < n && a[sel][c] == 0) ++sel;
        if (sel == n) return 0;
        if (sel != c) swap(a[sel], a[c]), det = (MOD - det) % MOD;
        det = det * a[c][c] % MOD;
        ll inv = power(a[c][c], MOD - 2, MOD);
        for (int i = c + 1; i < n; ++i) {
            ll f = a[i][c] * inv % MOD;
            for (int j = c; j < n; ++j) a[i][j] = (a[i][j] - f * a[c][j] % MOD + MOD) % MOD;
        }
    }
    return det;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<vector<ll>> a(n, vector<ll>(n));
    for (auto& row : a)
        for (ll& v : row) cin >> v, v = (v % MOD + MOD) % MOD;
    cout << determinant(a) << "\n";
}
