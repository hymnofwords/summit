#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
long long power(long long b, long long e) { long long r = 1; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }
int main() {
    int n, k; long long a, b;
    cin >> n >> k >> a >> b;
    long long numer = 0;                               // among the b^n equally likely detailed outcomes
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (__builtin_popcount(mask) != k) continue;
        long long w = 1;
        for (int i = 0; i < n; ++i) w = w * ((mask >> i & 1) ? a : b - a) % MOD;
        numer = (numer + w) % MOD;
    }
    cout << numer * power(power(b, n), MOD - 2) % MOD << "\n";
}
