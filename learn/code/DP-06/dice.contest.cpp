#include <bits/stdc++.h>
using namespace std;
// [region snippet]
const long long MOD = 998244353;
long long power(long long b, long long e) { long long r = 1; for (b %= MOD; e; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD; return r; }
// ways for n dice with faces 1..m to total exactly s
long long countRolls(int n, int m, int s) {
    vector<long long> d(s + 1, 0), pre(s + 2, 0);
    d[0] = 1;
    for (int die = 0; die < n; ++die) {
        for (int t = 0; t <= s; ++t) pre[t + 1] = (pre[t] + d[t]) % MOD;
        for (int t = 0; t <= s; ++t)                    // d[t] = old d[t-m] + ... + old d[t-1]
            d[t] = (pre[t] - pre[max(0, t - m)] + MOD) % MOD;
    }
    return d[s];
}
// [endregion]
int main() {
    int n, m, s;
    cin >> n >> m >> s;
    long long ways = countRolls(n, m, s);
    long long prob = ways * power(power(m, n), MOD - 2) % MOD;
    cout << ways << " " << prob << "\n";
}
