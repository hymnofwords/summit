#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// number of walks with exactly k edges from vertex 0 to vertex n-1 of a directed graph, mod 1e9+7
const ll MOD = 1000000007;
using Matrix = vector<vector<ll>>;
Matrix multiply(const Matrix& a, const Matrix& b) {
    int n = a.size();
    Matrix c(n, vector<ll>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int k = 0; k < n; ++k)
            for (int j = 0; j < n; ++j) c[i][j] = (c[i][j] + a[i][k] * b[k][j]) % MOD;
    return c;
}
ll walks(int n, const vector<pair<int, int>>& edges, ll k) {
    Matrix base(n, vector<ll>(n, 0)), result = base;
    for (auto [a, b] : edges) ++base[a][b];
    for (int i = 0; i < n; ++i) result[i][i] = 1;
    for (; k > 0; k >>= 1, base = multiply(base, base))
        if (k & 1) result = multiply(result, base);
    return result[0][n - 1];
}
// [endregion]
int main() {
    int n, m;
    ll k;
    cin >> n >> m >> k;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b;
    cout << walks(n, e, k) << "\n";
}
