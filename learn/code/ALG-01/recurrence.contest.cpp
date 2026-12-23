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
// f(n) = c[0] f(n-1) + ... + c[d-1] f(n-d), with f(0..d-1) given
long long term(const vector<long long>& c, const vector<long long>& first, long long n) {
    int d = c.size();
    if (n < d) return first[n] % MOD;
    Matrix t(d, vector<long long>(d, 0));
    for (int j = 0; j < d; ++j) t[0][j] = c[j] % MOD;
    for (int i = 1; i < d; ++i) t[i][i - 1] = 1;           // shift the older values down
    Matrix p = power(t, n - d + 1);
    long long result = 0;
    for (int j = 0; j < d; ++j) result = (result + p[0][j] * (first[d - 1 - j] % MOD)) % MOD;
    return result;
}
// [endregion]
int main() {
    int d;
    long long n;
    cin >> d >> n;
    vector<long long> c(d), first(d);
    for (auto& x : c) cin >> x;
    for (auto& x : first) cin >> x;
    cout << term(c, first, n) << "\n";
}
