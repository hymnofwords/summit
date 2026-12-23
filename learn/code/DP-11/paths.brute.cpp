#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int h, w, n;
    cin >> h >> w >> n;
    vector<pair<int, int>> blocked(n);
    for (auto& [r, c] : blocked) cin >> r >> c;
    vector<vector<ll>> dp(h, vector<ll>(w, 0));
    set<pair<int, int>> bad(blocked.begin(), blocked.end());
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c) {
            if (bad.count({r, c})) continue;
            if (r == 0 && c == 0) dp[r][c] = 1;
            else dp[r][c] = ((r ? dp[r - 1][c] : 0) + (c ? dp[r][c - 1] : 0)) % 1000000007;
        }
    cout << dp[h - 1][w - 1] << "\n";
}
