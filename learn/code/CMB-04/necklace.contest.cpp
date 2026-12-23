#include <bits/stdc++.h>
using namespace std;
// [region snippet]
const long long MOD = 1000000007;
long long power(long long b, long long e) { long long r = 1; for (b %= MOD; e; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD; return r; }
// strings of length n over k letters, counted up to rotation
long long necklaces(long long n, long long k) {
    long long total = 0;
    for (long long d = 1; d * d <= n; ++d) {
        if (n % d) continue;
        for (long long g : {d, n / d}) {
            long long phi = 1, rest = n / g;             // rotations with gcd(shift, n) = g
            for (long long p = 2; p * p <= rest; ++p)
                if (rest % p == 0) {
                    phi *= p - 1;
                    for (rest /= p; rest % p == 0; rest /= p) phi *= p;
                }
            if (rest > 1) phi *= rest - 1;
            total = (total + phi % MOD * power(k, g)) % MOD;
            if (d * d == n) break;
        }
    }
    return total * power(n, MOD - 2) % MOD;
}
// [endregion]
int main() {
    long long n, k;
    cin >> n >> k;
    cout << necklaces(n, k) << "\n";
}
