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
// inverse modulo p by reducing [A | I] to [I | inverse]; empty result when A is singular
vector<vector<ll>> inverse(vector<vector<ll>> a, ll p) {
    int n = a.size();
    for (int i = 0; i < n; ++i) a[i].resize(2 * n, 0), a[i][n + i] = 1;
    for (int c = 0; c < n; ++c) {
        int sel = c;
        while (sel < n && a[sel][c] == 0) ++sel;
        if (sel == n) return {};
        swap(a[sel], a[c]);
        ll inv = power(a[c][c], p - 2, p);
        for (ll& v : a[c]) v = v * inv % p;
        for (int i = 0; i < n; ++i)
            if (i != c && a[i][c] != 0) {
                ll f = a[i][c];
                for (int j = 0; j < 2 * n; ++j) a[i][j] = (a[i][j] - f * a[c][j] % p + p) % p;
            }
    }
    for (auto& row : a) row.erase(row.begin(), row.begin() + n);
    return a;
}
// [endregion]
int main() {
    int n;
    ll p;
    cin >> n >> p;
    vector<vector<ll>> a(n, vector<ll>(n));
    for (auto& row : a)
        for (ll& v : row) cin >> v;
    auto b = inverse(a, p);
    if (b.empty()) cout << "NO";
    for (auto& row : b)
        for (ll v : row) cout << v << " ";
    cout << "\n";
}
