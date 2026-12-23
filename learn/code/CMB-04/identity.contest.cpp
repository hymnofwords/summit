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
// C(l, k) + C(l+1, k) + ... + C(r, k), by the hockey stick identity
long long columnSum(const Binom& b, int l, int r, int k) {
    return (b.c(r + 1, k + 1) - b.c(l, k + 1) + MOD) % MOD;
}
// [endregion]
int main() {
    int q;
    cin >> q;
    Binom b(400001);
    while (q--) {
        int l, r, k;
        cin >> l >> r >> k;
        cout << columnSum(b, l, r, k) << "\n";
    }
}
