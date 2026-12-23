#include <bits/stdc++.h>
using namespace std;
int main() {
    int H, W, K;
    cin >> H >> W >> K;
    vector<vector<long long>> g(H + 1, vector<long long>(W + 1, 0));
    set<pair<int, int>> bad;
    for (int i = 0; i < K; ++i) { int r, c; cin >> r >> c; bad.insert({r, c}); }
    for (int r = 1; r <= H; ++r)
        for (int c = 1; c <= W; ++c) {
            if (bad.count({r, c})) continue;
            g[r][c] = (r == 1 && c == 1) ? 1 : ((r > 1 ? g[r - 1][c] : 0) + (c > 1 ? g[r][c - 1] : 0)) % 1000000007;
        }
    cout << g[H][W] << "\n";
}
