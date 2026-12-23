#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// right/down paths from (0,0) to (h-1,w-1) that avoid n blocked cells, modulo 1e9+7
const ll MOD = 1000000007;
ll countPaths(int h, int w, vector<pair<int, int>> blocked) {
    vector<ll> f(h + w + 1, 1), inv(h + w + 1, 1);
    auto power = [](ll a, ll e) {
        ll r = 1;
        for (; e; e >>= 1, a = a * a % MOD)
            if (e & 1) r = r * a % MOD;
        return r;
    };
    for (int i = 1; i <= h + w; ++i) f[i] = f[i - 1] * i % MOD, inv[i] = power(f[i], MOD - 2);
    auto ways = [&](int dr, int dc) { return dr < 0 || dc < 0 ? 0 : f[dr + dc] * inv[dr] % MOD * inv[dc] % MOD; };
    sort(blocked.begin(), blocked.end());
    blocked.push_back({h - 1, w - 1});                    // the target is treated as the last point
    vector<ll> first(blocked.size());                     // paths whose first blocked cell is this one
    for (int i = 0; i < (int)blocked.size(); ++i) {
        auto [r, c] = blocked[i];
        first[i] = ways(r, c);
        for (int j = 0; j < i; ++j)
            first[i] = (first[i] - first[j] * ways(r - blocked[j].first, c - blocked[j].second)) % MOD;
        first[i] = (first[i] + MOD) % MOD;
    }
    return first.back();
}
// [endregion]
int main() {
    int h, w, n;
    cin >> h >> w >> n;
    vector<pair<int, int>> blocked(n);
    for (auto& [r, c] : blocked) cin >> r >> c;
    cout << countPaths(h, w, blocked) << "\n";
}
