// Brute force: relax the distance of every (cell, breaks used) pair until nothing changes.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int h, w, k;
    cin >> h >> w >> k;
    vector<string> g(h);
    for (auto& s : g) cin >> s;
    const int INF = 1e9;
    vector<vector<vector<int>>> d(h, vector<vector<int>>(w, vector<int>(k + 1, INF)));
    d[0][0][0] = 0;
    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    for (bool changed = true; changed;) {
        changed = false;
        for (int r = 0; r < h; ++r) for (int c = 0; c < w; ++c) for (int u = 0; u <= k; ++u) {
            if (d[r][c][u] == INF) continue;
            for (int x = 0; x < 4; ++x) {
                int nr = r + dr[x], nc = c + dc[x];
                if (nr < 0 || nr >= h || nc < 0 || nc >= w) continue;
                int nu = u + (g[nr][nc] == '#');
                if (nu <= k && d[r][c][u] + 1 < d[nr][nc][nu]) { d[nr][nc][nu] = d[r][c][u] + 1; changed = true; }
            }
        }
    }
    int best = INF;
    for (int u = 0; u <= k; ++u) best = min(best, d[h - 1][w - 1][u]);
    cout << (best == INF ? -1 : best) << "\n";
}
