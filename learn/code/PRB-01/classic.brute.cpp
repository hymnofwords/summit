#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
long long power(long long b, long long e) { long long r = 1; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }
int main() {
    int m, n;
    cin >> m >> n;
    long long total = 1, d = 0, x = 0;
    for (int i = 0; i < n; ++i) total *= m;
    for (long long code = 0; code < total; ++code) {
        long long c = code;
        set<int> seen;
        for (int i = 0; i < n; ++i) seen.insert(c % m + 1), c /= m;
        d += seen.size();
        x += *seen.rbegin();
    }
    long long inv = power(total % MOD, MOD - 2);
    cout << d % MOD * inv % MOD << " " << x % MOD * inv % MOD << "\n";
}
