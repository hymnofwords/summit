#include <bits/stdc++.h>
using namespace std;
// [region solve]
long long countTilings(const vector<string>& g) {
    const long long MOD = 1000000007;
    int h = g.size(), w = g[0].size();
    vector<long long> dp(1 << w, 0);               // bit c: column c of the current row onwards is already filled
    dp[0] = 1;
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c) {              // decide the cell (r, c)
            vector<long long> next(1 << w, 0);
            for (int mask = 0; mask < (1 << w); ++mask) {
                long long ways = dp[mask];
                if (!ways) continue;
                auto add = [&](int m) { next[m] = (next[m] + ways) % MOD; };
                bool filled = mask >> c & 1;
                if (filled || g[r][c] == '#') {
                    if (!(filled && g[r][c] == '#')) add(mask & ~(1 << c));
                    continue;
                }
                if (r + 1 < h && g[r + 1][c] == '.') add(mask | 1 << c);                  // stand a domino down
                if (c + 1 < w && g[r][c + 1] == '.' && !(mask >> (c + 1) & 1))
                    add(mask | 1 << (c + 1));                                            // lay one to the right
            }
            dp.swap(next);
        }
    return dp[0];
}
// [endregion]
int main() {
    int h, w;
    cin >> h >> w;
    vector<string> g(h);
    for (auto& row : g) cin >> row;
    cout << countTilings(g) << "\n";
}
