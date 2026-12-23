// Input: k n, then k minimums. Output: solutions of x1+..+xk = n with xi >= lo_i, mod 1e9+7.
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
long long countSplits(long long n, const vector<long long>& lo) {
    long long k = lo.size();
    for (long long l : lo) n -= l;                 // hand out the compulsory items first
    if (n < 0) return 0;
    Choose C(n + k);
    return C(n + k - 1, k - 1);                    // n stars and k - 1 bars
}
// [endregion]
int main() {
    int k; long long n;
    cin >> k >> n;
    vector<long long> lo(k);
    for (auto& x : lo) cin >> x;
    cout << countSplits(n, lo) << "\n";
}
