// Parsing, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long MOD = 998244353;
    int m, b, t;
    cin >> m >> b;
    vector<array<int, 3>> R(b);
    for (auto& r : R) cin >> r[0] >> r[1] >> r[2];
    cin >> t;
    vector<pair<int, char>> S(t);
    for (auto& s : S) cin >> s.first >> s.second;
    string w;
    cin >> w;
    int n = w.size();
    // [region snippet]
    vector<vector<vector<long long>>> f(n, vector<vector<long long>>(n, vector<long long>(m, 0)));
    for (int i = 0; i < n; ++i)
        for (auto& [a, ch] : S) if (ch == w[i]) f[i][i][a] = (f[i][i][a] + 1) % MOD;
    for (int len = 2; len <= n; ++len)
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            for (auto& rule : R)
                for (int k = l; k < r; ++k)
                    f[l][r][rule[0]] = (f[l][r][rule[0]] + f[l][k][rule[1]] * f[k + 1][r][rule[2]]) % MOD;
        }
    // [endregion]
    printf("%lld\n", f[0][n - 1][0]);
}
