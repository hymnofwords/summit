// Brute force: sweep the whole grid again and again until no cell improves.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int h, w;
    cin >> h >> w;
    vector<string> g(h);
    for (auto& r : g) cin >> r;
    vector<vector<long long>> d(h, vector<long long>(w, 1e18));
    d[0][0] = 0;
    for (bool ch = true; ch;) {
        ch = false;
        for (int r = 0; r < h; ++r)
            for (int c = 0; c < w; ++c)
                for (auto [dr, dc] : vector<pair<int, int>>{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) {
                    int nr = r + dr, nc = c + dc;
                    if (nr < 0 || nr >= h || nc < 0 || nc >= w) continue;
                    if (d[r][c] + (g[nr][nc] - '0') < d[nr][nc]) { d[nr][nc] = d[r][c] + (g[nr][nc] - '0'); ch = true; }
                }
    }
    cout << d[h - 1][w - 1] << "\n";
}
