// Brute force: a separate search from every lamp; each cell keeps the smallest distance found.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int h, w;
    cin >> h >> w;
    vector<string> g(h);
    for (auto& s : g) cin >> s;
    const int INF = 1e9;
    vector<vector<int>> best(h, vector<int>(w, INF));
    for (int sr = 0; sr < h; ++sr)
        for (int sc = 0; sc < w; ++sc) {
            if (g[sr][sc] != 'L') continue;
            vector<vector<int>> d(h, vector<int>(w, INF));
            d[sr][sc] = 0;
            deque<pair<int, int>> q = {{sr, sc}};
            while (!q.empty()) {
                auto [r, c] = q.front(); q.pop_front();
                int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
                for (int k = 0; k < 4; ++k) {
                    int nr = r + dr[k], nc = c + dc[k];
                    if (nr < 0 || nr >= h || nc < 0 || nc >= w || g[nr][nc] == '#' || d[nr][nc] != INF) continue;
                    d[nr][nc] = d[r][c] + 1;
                    q.push_back({nr, nc});
                }
            }
            for (int r = 0; r < h; ++r) for (int c = 0; c < w; ++c) best[r][c] = min(best[r][c], d[r][c]);
        }
    int worst = 0, dark = 0;
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c) {
            if (g[r][c] == '#') continue;
            if (best[r][c] == INF) ++dark; else worst = max(worst, best[r][c]);
        }
    cout << worst << " " << dark << "\n";
}
