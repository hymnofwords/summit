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
// strings of length n over the first k letters where no listed pair appears side by side
long long countStrings(int k, const vector<pair<int, int>>& banned, long long n) {
    if (n == 0) return 1;
    Matrix t(k, vector<long long>(k, 1));
    for (auto [x, y] : banned) t[x][y] = 0;
    Matrix p = power(t, n - 1);                             // n - 1 adjacent positions
    long long total = 0;
    for (auto& row : p)
        for (long long x : row) total = (total + x) % MOD;
    return total;
}
// [endregion]
int main() {
    int k, m;
    long long n;
    cin >> k >> m >> n;
    vector<pair<int, int>> banned(m);
    for (auto& [x, y] : banned) {
        string s;
        cin >> s;
        x = s[0] - 'a';
        y = s[1] - 'a';
    }
    cout << countStrings(k, banned, n) << "\n";
}
