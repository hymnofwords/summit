#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;
typedef vector<vector<ll>> M;
M mul(const M& a, const M& b) {
    size_t n = a.size();
    M c(n, vector<ll>(n, 0));
    for (size_t i = 0; i < n; ++i)
        for (size_t t = 0; t < n; ++t)
            for (size_t j = 0; j < n; ++j) c[i][j] = (c[i][j] + a[i][t] * b[t][j]) % MOD;
    return c;
}
int main() {
    int n, m;
    ll k;
    cin >> n >> m >> k;
    vector<pair<int, int>> edges(m);
    for (auto& [a, b] : edges) cin >> a >> b;
    M a(n, vector<ll>(n, 0)), r = a;
    for (auto [x, y] : edges) ++a[x][y];
    for (int i = 0; i < n; ++i) r[i][i] = 1;
    for (; k > 0; k >>= 1, a = mul(a, a))
        if (k & 1) r = mul(r, a);
    cout << r[0][n - 1] << "\n";
}
