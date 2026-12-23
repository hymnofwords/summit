#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// domino tilings of the free cells, processing one cell at a time (broken profile)
ll tilings(const vector<string>& g) {
    int h = g.size(), w = g[0].size();
    vector<ll> dp(1 << w, 0);
    dp[0] = 1;                                            // bit c: cell at column c is already covered
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c) {
            vector<ll> next(1 << w, 0);
            for (int mask = 0; mask < (1 << w); ++mask) {
                if (!dp[mask]) continue;
                bool covered = mask >> c & 1;
                if (g[r][c] == '#' || covered) {
                    if (!(g[r][c] == '#' && covered)) next[mask & ~(1 << c)] += dp[mask];
                    continue;
                }
                if (r + 1 < h && g[r + 1][c] == '.') next[mask | 1 << c] += dp[mask];              // vertical
                if (c + 1 < w && g[r][c + 1] == '.' && !(mask >> (c + 1) & 1)) next[mask | 1 << (c + 1)] += dp[mask];  // horizontal
            }
            dp = next;
        }
    return dp[0];
}
// [endregion]
int main() {
    int h, w;
    cin >> h >> w;
    vector<string> g(h);
    for (string& row : g) cin >> row;                     // '.' free, '#' blocked
    cout << tilings(g) << "\n";
}
