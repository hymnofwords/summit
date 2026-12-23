#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// number of ways to cover the free cells with dominoes, mod 1e9+7 (height at most about 15)
ll tilings(const vector<string>& g) {
    const ll MOD = 1000000007;
    int h = g.size(), w = g[0].size();
    vector<ll> dp(1 << h, 0);
    dp[0] = 1;                                                  // bit r: cell r of this column is already filled
    for (int c = 0; c < w; ++c)
        for (int r = 0; r < h; ++r) {
            vector<ll> next(1 << h, 0);
            for (int mask = 0; mask < (1 << h); ++mask) {
                if (!dp[mask]) continue;
                bool filled = mask >> r & 1, wall = g[r][c] == '#';
                auto add = [&](int m) { next[m] = (next[m] + dp[mask]) % MOD; };
                if (filled || wall) {
                    if (!(filled && wall)) add(mask & ~(1 << r));
                    continue;
                }
                if (c + 1 < w && g[r][c + 1] != '#') add(mask | 1 << r);                       // lie across
                if (r + 1 < h && !(mask >> (r + 1) & 1) && g[r + 1][c] != '#') add(mask | 1 << (r + 1));  // stand
            }
            dp = move(next);
        }
    return dp[0];
}
// [endregion]
int main() {
    int h, w;
    cin >> h >> w;
    vector<string> g(h);
    for (auto& r : g) cin >> r;
    cout << tilings(g) << "\n";
}
