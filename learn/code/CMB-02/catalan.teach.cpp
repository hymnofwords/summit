// Input: n and a prefix of brackets ("-" for empty). Output: balanced sequences of n pairs starting with it, mod 1e9+7.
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
long long completions(int n, const string& prefix) {
    int open = 0, height = 0;
    for (char c : prefix) {
        if (c == '(') ++open, ++height; else --height;
        if (height < 0 || open > n) return 0;      // the prefix is already broken
    }
    int left = 2 * n - (int)prefix.size();         // characters still to write
    int up = n - open;                             // of which this many are '('
    if (left < 0) return 0;
    Choose C(left);
    // all ways, minus those that dip below zero (mirror them at the first dip)
    return (C(left, up) - C(left, up + height + 1) + MOD) % MOD;
}
// [endregion]
int main() {
    int n; string s;
    cin >> n >> s;
    if (s == "-") s = "";
    cout << completions(n, s) << "\n";
}
