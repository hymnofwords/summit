#include <bits/stdc++.h>
using namespace std;
int main() {
    int h, w; scanf("%d %d", &h, &w);
    vector<string> g(h);
    for (auto& s : g) { char b[2048]; scanf("%s", b); s = b; }
    vector<vector<int>> lab(h, vector<int>(w, -1));
    for (int r = 0; r < h; ++r) for (int c = 0; c < w; ++c) if (g[r][c] == '.') lab[r][c] = r * w + c;
    for (bool ch = true; ch;) {
        ch = false;
        for (int r = 0; r < h; ++r) for (int c = 0; c < w; ++c) if (lab[r][c] >= 0) {
            int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < h && nc >= 0 && nc < w && lab[nr][nc] >= 0 && lab[nr][nc] < lab[r][c]) { lab[r][c] = lab[nr][nc]; ch = true; }
            }
        }
    }
    map<int, int> cnt; int best = 0;
    for (auto& row : lab) for (int x : row) if (x >= 0) best = max(best, ++cnt[x]);
    printf("%d\n", best);
}
