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
// reduce [A | b] modulo a prime p; returns the number of free variables, or -1 if there is no solution
int solve(vector<vector<ll>> a, int vars, ll p, vector<ll>& x) {
    int rows = a.size(), r = 0;
    vector<int> pivotRow(vars, -1);
    for (int c = 0; c < vars && r < rows; ++c) {
        int sel = r;
        while (sel < rows && a[sel][c] == 0) ++sel;
        if (sel == rows) continue;                      // no pivot: variable c is free
        swap(a[sel], a[r]);
        ll inv = power(a[r][c], p - 2, p);
        for (ll& v : a[r]) v = v * inv % p;
        for (int i = 0; i < rows; ++i)
            if (i != r && a[i][c] != 0) {
                ll f = a[i][c];
                for (int j = c; j <= vars; ++j) a[i][j] = (a[i][j] - f * a[r][j] % p + p) % p;
            }
        pivotRow[c] = r++;
    }
    for (int i = r; i < rows; ++i)
        if (a[i][vars] != 0) return -1;                 // a row reading 0 = nonzero
    x.assign(vars, 0);
    for (int c = 0; c < vars; ++c)
        if (pivotRow[c] >= 0) x[c] = a[pivotRow[c]][vars];
    return vars - r;
}
// [endregion]
int main() {
    int n, m;
    ll p;
    cin >> n >> m >> p;
    vector<vector<ll>> a(n, vector<ll>(m + 1));
    for (auto& row : a)
        for (ll& v : row) cin >> v;
    vector<ll> x;
    int free = solve(a, m, p, x);
    ll count = 0;
    if (free >= 0) count = 1;
    for (int i = 0; i < free; ++i) count *= p;
    cout << count;
    if (free == 0)
        for (ll v : x) cout << " " << v;
    cout << "\n";
}
