#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
long long power(long long b, long long e) { long long r = 1; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }
int main() {
    long long m, n;
    cin >> m >> n;
    // [region snippet]
    long long inv = power(m, MOD - 2), sum = 0;
    for (long long v = 1; v < m; ++v) sum = (sum + power(v, n)) % MOD;
    long long all = power(inv, n);
    long long d = m * ((1 + MOD - power(m - 1, n) * all % MOD) % MOD) % MOD;
    long long x = (m + MOD - sum * all % MOD) % MOD;
    // [endregion]
    cout << d << " " << x << "\n";
}
