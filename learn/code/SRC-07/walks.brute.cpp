#include <bits/stdc++.h>
using namespace std;
int h, w, L, tr, tc;
string g[6];
bool seen[6][6];
long long go(int r, int c, int steps) {                  // no pruning: every self-avoiding walk of at most L moves
    if (r == tr && c == tc) return steps == L;
    if (steps == L) return 0;
    long long total = 0;
    static const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    for (int d = 0; d < 4; ++d) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= h || nc < 0 || nc >= w || g[nr][nc] == '#' || seen[nr][nc]) continue;
        seen[nr][nc] = true; total += go(nr, nc, steps + 1); seen[nr][nc] = false;
    }
    return total;
}
int main() {
    cin >> h >> w >> L;
    int sr = 0, sc = 0;
    for (int r = 0; r < h; ++r) { cin >> g[r]; for (int c = 0; c < w; ++c) { if (g[r][c] == 'S') { sr = r; sc = c; } if (g[r][c] == 'T') { tr = r; tc = c; } } }
    seen[sr][sc] = true;
    printf("%lld\n", go(sr, sc, 0));
}
