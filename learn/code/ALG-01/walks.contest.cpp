#include <bits/stdc++.h>
using namespace std;
// [region snippet]
const long long MOD = 1000000007;
using Matrix = vector<vector<long long>>;
Matrix multiply(const Matrix& a, const Matrix& b) {
    int n = a.size(), m = b.size(), k = b[0].size();
    Matrix c(n, vector<long long>(k, 0));
    for (int i = 0; i < n; ++i)
        for (int t = 0; t < m; ++t)
            for (int j = 0; j < k; ++j)
                c[i][j] = (c[i][j] + a[i][t] * b[t][j]) % MOD;
    return c;
}
Matrix power(Matrix base, long long e) {
    int n = base.size();
    Matrix result(n, vector<long long>(n, 0));
    for (int i = 0; i < n; ++i) result[i][i] = 1;          // the identity
    for (; e; e >>= 1) {
        if (e & 1) result = multiply(result, base);
        base = multiply(base, base);
    }
    return result;
}
// number of walks with exactly k edges from a to b
long long walks(int n, const vector<pair<int, int>>& edges, int a, int b, long long k) {
    Matrix t(n, vector<long long>(n, 0));
    for (auto [u, v] : edges) t[u][v]++;                   // parallel edges add up
    return power(t, k)[a][b];
}
// [endregion]
int main() {
    int n, m, a, b;
    long long k;
    cin >> n >> m >> a >> b >> k;
    vector<pair<int, int>> e(m);
    for (auto& [u, v] : e) cin >> u >> v, --u, --v;
    cout << walks(n, e, a - 1, b - 1, k) << "\n";
}
