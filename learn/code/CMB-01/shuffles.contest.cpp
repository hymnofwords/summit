// "Playlist shuffles", contest version with a reusable combinatorics struct.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region snippet]
// Factorials and inverse factorials modulo a prime MOD > N. O(N + log MOD) to build, O(1) per C(n, k).
struct Comb {
    static constexpr ll MOD = 1'000'000'007;
    vector<ll> f, inv;
    static ll pw(ll b, ll e) { ll r = 1; b %= MOD; for (; e; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD; return r; }
    Comb(int N) : f(N + 1, 1), inv(N + 1, 1) {
        for (int i = 1; i <= N; i++) f[i] = f[i - 1] * i % MOD;
        inv[N] = pw(f[N], MOD - 2);
        for (int i = N; i > 0; i--) inv[i - 1] = inv[i] * i % MOD;
    }
    ll C(int n, int k) const { return k < 0 || k > n ? 0 : f[n] * inv[k] % MOD * inv[n - k] % MOD; }
    ll P(int n, int k) const { return k < 0 || k > n ? 0 : f[n] * inv[n - k] % MOD; }
};
// [endregion]

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    Comb cb(1000001);
    int t; cin >> t;
    while (t--) {
        int n, k; cin >> n >> k;
        cout << cb.f[n - k] * cb.C(n - k + 1, k) % Comb::MOD * cb.f[k] % Comb::MOD << '\n';
    }
}
