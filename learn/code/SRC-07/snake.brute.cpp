#include <bits/stdc++.h>
using namespace std;
int h, w, best;
string g[6];
bool used[6][6];
void go(int r, int c, int steps) {                      // every self-avoiding walk, no bound
    best = max(best, steps);
    static const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    for (int d = 0; d < 4; ++d) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= h || nc < 0 || nc >= w || used[nr][nc] || g[nr][nc] == '#') continue;
        used[nr][nc] = true; go(nr, nc, steps + 1); used[nr][nc] = false;
    }
}
int main() {
    cin >> h >> w;
    int sr = 0, sc = 0;
    for (int r = 0; r < h; ++r) { cin >> g[r]; for (int c = 0; c < w; ++c) if (g[r][c] == 'S') { sr = r; sc = c; } }
    used[sr][sc] = true;
    go(sr, sc, 0);
    printf("%d\n", best);
}
