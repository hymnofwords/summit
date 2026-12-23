#include <bits/stdc++.h>
using namespace std;
// [region snippet]
const long long MOD = 1000000007;
long long power(long long b, long long e) { long long r = 1; for (b %= MOD; e; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD; return r; }
struct Binom {
    vector<long long> f, inv;
    Binom(int n) : f(n + 1, 1), inv(n + 1, 1) {
        for (int i = 1; i <= n; ++i) f[i] = f[i - 1] * i % MOD;
        inv[n] = power(f[n], MOD - 2);
        for (int i = n; i > 0; --i) inv[i - 1] = inv[i] * i % MOD;
    }
    long long c(int n, int k) const {
        if (k < 0 || k > n) return 0;
        return f[n] * inv[k] % MOD * inv[n - k] % MOD;
    }
};
// completions of a bracket prefix into a correct sequence of total length len
long long completions(const string& prefix, int len) {
    int bal = 0;
    for (char ch : prefix) {
        bal += ch == '(' ? 1 : -1;
        if (bal < 0) return 0;                        // already broken
    }
    int m = len - (int)prefix.size();
    if (m < bal || (m - bal) % 2) return 0;
    int up = (m - bal) / 2;                           // opening brackets still to place
    Binom b(m + 1);
    return (b.c(m, up) - b.c(m, up - 1) + MOD) % MOD;
}
// [endregion]
int main() {
    int len;
    string p;
    cin >> len >> p;
    if (p == "-") p = "";
    cout << completions(p, len) << "\n";
}
