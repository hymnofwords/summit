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
    int H, W, K;
    cin >> H >> W >> K;
    vector<pair<int, int>> p(K);
    for (auto& [r, c] : p) cin >> r >> c;
    // [region snippet]
    Choose C(H + W);
    sort(p.begin(), p.end());
    p.push_back({H, W});
    vector<long long> dp(K + 1);
    for (int i = 0; i <= K; ++i) {
        auto [r, c] = p[i];
        dp[i] = C(r + c - 2, r - 1);
        for (int j = 0; j < i; ++j)
            if (p[j].second <= c)
                dp[i] = (dp[i] + MOD - dp[j] * C(r - p[j].first + c - p[j].second, r - p[j].first) % MOD) % MOD;
    }
    // [endregion]
    cout << dp[K] << "\n";
}
