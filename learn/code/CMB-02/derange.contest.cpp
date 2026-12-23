#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
long long power(long long b, long long e) { long long r = 1; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }
struct Choose {
    vector<long long> f, inv;
    Choose(int n) : f(n + 1, 1), inv(n + 1, 1) {
        for (int i = 1; i <= n; ++i) f[i] = f[i - 1] * i % MOD;
        inv[n] = power(f[n], MOD - 2);
        for (int i = n; i > 0; --i) inv[i - 1] = inv[i] * i % MOD;
    }
    long long operator()(int n, int k) const { return k < 0 || k > n ? 0 : f[n] * inv[k] % MOD * inv[n - k] % MOD; }
};
int main() {
    int n, k;
    cin >> n >> k;
    // [region snippet]
    long long ans = 0;
    if (k <= n) {
        long long d = 1;                                   // D0
        for (int i = 1; i <= n - k; ++i) d = (i * d + (i % 2 ? -1 : 1) + MOD) % MOD;
        Choose C(n);
        ans = C(n, k) * d % MOD;
    }
    // [endregion]
    cout << ans << "\n";
}
