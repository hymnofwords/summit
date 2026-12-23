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
// [endregion]
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    Matrix a(n, vector<long long>(m)), b(m, vector<long long>(k));
    for (auto& row : a) for (auto& x : row) cin >> x;
    for (auto& row : b) for (auto& x : row) cin >> x;
    for (auto& row : multiply(a, b))
        for (int j = 0; j < k; ++j) cout << row[j] << " \n"[j + 1 == k];
}
