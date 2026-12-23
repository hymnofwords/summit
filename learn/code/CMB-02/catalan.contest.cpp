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
    int n; string s;
    cin >> n >> s;
    if (s == "-") s = "";
    int h = 0, o = 0; bool ok = true;
    for (char c : s) { c == '(' ? (++h, ++o) : --h; ok = ok && h >= 0 && o <= n; }
    // [region snippet]
    long long ans = 0;
    int left = 2 * n - (int)s.size();
    if (ok && left >= 0) { Choose C(left); ans = (C(left, n - o) - C(left, n - o + h + 1) + MOD) % MOD; }
    // [endregion]
    cout << ans << "\n";
}
