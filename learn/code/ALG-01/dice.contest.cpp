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
// ordered sequences of die rolls (faces 1..6) that add up to exactly n
long long rollSequences(long long n) {
    Matrix t(6, vector<long long>(6, 0));
    for (int j = 0; j < 6; ++j) t[0][j] = 1;                // the new value is the sum of the last six
    for (int i = 1; i < 6; ++i) t[i][i - 1] = 1;
    return power(t, n)[0][0];                               // start state: one way for 0, none below
}
// [endregion]
int main() {
    long long n;
    cin >> n;
    cout << rollSequences(n) << "\n";
}
