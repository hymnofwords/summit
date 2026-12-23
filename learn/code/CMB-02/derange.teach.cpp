// Input: n k. Output: permutations of n items with exactly k fixed points, mod 1e9+7.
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
// [region solve]
long long exactlyFixed(int n, int k) {
    if (k < 0 || k > n) return 0;
    int m = n - k;
    long long prev = 1, cur = 0;                   // D0 = 1, D1 = 0
    for (int i = 2; i <= m; ++i) {
        long long next = (i - 1) * (cur + prev) % MOD;
        prev = cur, cur = next;
    }
    long long d = m == 0 ? 1 : cur;
    Choose C(n);
    return C(n, k) * d % MOD;                      // pick the fixed ones, derange the rest
}
// [endregion]
int main() {
    int n, k;
    cin >> n >> k;
    cout << exactlyFixed(n, k) << "\n";
}
