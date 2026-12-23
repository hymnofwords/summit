#include <bits/stdc++.h>
using namespace std;
int main() {
    int h, w;
    scanf("%d %d", &h, &w);
    vector<vector<int>> day(h, vector<int>(w));
    for (auto& row : day) for (int& x : row) scanf("%d", &x);
    int best = 0;
    for (int t = 0; t <= h * w; ++t) {
        vector<vector<int>> seen(h, vector<int>(w, 0));
        queue<pair<int, int>> q;
        for (int c = 0; c < w; ++c) if (day[0][c] > t) seen[0][c] = 1, q.push({0, c});
        bool ok = false;
        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();
            if (r == h - 1) ok = true;
            int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
            for (int k = 0; k < 4; ++k) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr >= 0 && nr < h && nc >= 0 && nc < w && day[nr][nc] > t && !seen[nr][nc]) seen[nr][nc] = 1, q.push({nr, nc});
            }
        }
        if (ok) best = t;
    }
    printf("%d\n", best);
}
