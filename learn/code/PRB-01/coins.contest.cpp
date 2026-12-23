#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
long long power(long long b, long long e) { long long r = 1; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }
int main() {
    int n, k; long long a, b;
    cin >> n >> k >> a >> b;
    // [region snippet]
    long long ans = 0;
    if (k <= n) {
        long long c = 1, den = 1;
        for (int i = 1; i <= k; ++i) c = c * (n - k + i) % MOD, den = den * i % MOD;
        ans = c * power(den, MOD - 2) % MOD * power(a % MOD, k) % MOD * power((b - a) % MOD, n - k) % MOD
              * power(power(b % MOD, n), MOD - 2) % MOD;
    }
    // [endregion]
    cout << ans << "\n";
}
