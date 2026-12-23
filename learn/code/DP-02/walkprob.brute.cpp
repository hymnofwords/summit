// Brute force: follow every possible walk recursively, without any table (2^T walks at most).
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 998244353;
long long power(long long x, long long e) {
    long long r = 1;
    for (x %= MOD; e; e >>= 1, x = x * x % MOD)
        if (e & 1) r = r * x % MOD;
    return r;
}
int L, T;
long long pr, pl;
long long go(int x, int steps) {
    if (x == L) return 1;
    if (x == 0 || steps == T) return 0;
    return (pr * go(x + 1, steps + 1) + pl * go(x - 1, steps + 1)) % MOD;
}
int main() {
    int s;
    long long a, b;
    cin >> L >> T >> a >> b >> s;
    pr = a * power(b, MOD - 2) % MOD;
    pl = (1 - pr + MOD) % MOD;
    cout << go(s, 0) << "\n";
}
