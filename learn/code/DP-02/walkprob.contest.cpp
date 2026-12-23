// Drunk walk, contest version.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 998244353;
long long power(long long x, long long e) {
    long long r = 1;
    for (x %= MOD; e; e >>= 1, x = x * x % MOD)
        if (e & 1) r = r * x % MOD;
    return r;
}

int main() {
    int L, T, s;
    long long a, b;
    scanf("%d %d %lld %lld %d", &L, &T, &a, &b, &s);
    // [region snippet]
    long long pr = a * power(b, MOD - 2) % MOD, pl = (1 - pr + MOD) % MOD;
    vector<long long> p(L + 1, 0), q(L + 1);
    p[s] = 1;
    while (T--) {
        q = vector<long long>(L + 1, 0);
        q[0] = p[0], q[L] = p[L];
        for (int x = 1; x < L; ++x) q[x + 1] = (q[x + 1] + p[x] * pr) % MOD, q[x - 1] = (q[x - 1] + p[x] * pl) % MOD;
        p = q;
    }
    // [endregion]
    printf("%lld\n", p[L]);
}
