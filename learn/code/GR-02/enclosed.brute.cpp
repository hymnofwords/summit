#include <bits/stdc++.h>
using namespace std;
int main() {
    int h, w; scanf("%d %d", &h, &w);
    vector<string> g(h);
    for (auto& s : g) { char b[2048]; scanf("%s", b); s = b; }
    int cnt = 0;
    for (int r0 = 0; r0 < h; ++r0) for (int c0 = 0; c0 < w; ++c0) if (g[r0][c0] == '.') {
        vector<vector<int>> vis(h, vector<int>(w, 0));
        queue<pair<int, int>> q; q.push({r0, c0}); vis[r0][c0] = 1; bool escape = false;
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            if (r == 0 || c == 0 || r == h - 1 || c == w - 1) escape = true;
            int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < h && nc >= 0 && nc < w && g[nr][nc] == '.' && !vis[nr][nc]) { vis[nr][nc] = 1; q.push({nr, nc}); }
            }
        }
        if (!escape) ++cnt;
    }
    printf("%d\n", cnt);
}
