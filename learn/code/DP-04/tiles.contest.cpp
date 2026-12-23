#include <bits/stdc++.h>
using namespace std;
int main() {
    int h, w;
    cin >> h >> w;
    vector<string> g(h);
    for (auto& row : g) cin >> row;
    // [region snippet]
    const int MOD = 1000000007;
    vector<int> dp(1 << w, 0), nx(1 << w, 0);
    dp[0] = 1;
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c) {
            fill(nx.begin(), nx.end(), 0);
            for (int m = 0; m < (1 << w); ++m) {
                if (!dp[m]) continue;
                auto put = [&](int to) { nx[to] = (nx[to] + dp[m]) % MOD; };
                if (g[r][c] == '#') { if (!(m >> c & 1)) put(m); }
                else if (m >> c & 1) put(m ^ 1 << c);
                else {
                    if (r + 1 < h && g[r + 1][c] == '.') put(m | 1 << c);
                    if (c + 1 < w && g[r][c + 1] == '.' && !(m >> (c + 1) & 1)) put(m | 2 << c);
                }
            }
            dp.swap(nx);
        }
    // [endregion]
    cout << dp[0] << "\n";
}
