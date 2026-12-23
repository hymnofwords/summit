// Input: m n. Draw n values uniformly from 1..m. Output: expected number of distinct values and expected maximum, mod 1e9+7.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
long long power(long long b, long long e) { long long r = 1; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }
// [region solve]
pair<long long, long long> distinctAndMax(long long m, long long n) {
    long long inv = power(m % MOD, MOD - 2);
    long long miss = power((m - 1) % MOD * inv % MOD, n);      // one fixed value never appears
    long long distinct = m % MOD * ((1 - miss + MOD) % MOD) % MOD;
    long long best = m % MOD;                                  // E[max] = m - sum of P(max <= v), v < m
    for (long long v = 1; v < m; ++v)
        best = (best - power(v * inv % MOD, n) + MOD) % MOD;
    return {distinct, best};
}
// [endregion]
int main() {
    long long m, n;
    cin >> m >> n;
    auto [d, x] = distinctAndMax(m, n);
    cout << d << " " << x << "\n";
}
