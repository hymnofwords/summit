// Exact-length walks, contest version: the true shortest distance to T (around the walls) replaces the Manhattan distance.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int h, w, L, dist[6][6];
string g[6];
bool seen[6][6];

// [region snippet]
ll walk(int r, int c, int steps) {
    int left = L - steps;
    if (dist[r][c] == 0) return steps == L;                 // at T (distance 0)
    if (dist[r][c] > left) return 0;                              // too far around the walls
    ll total = 0;
    static const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    for (int d = 0; d < 4; ++d) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= h || nc < 0 || nc >= w || g[nr][nc] == '#' || seen[nr][nc]) continue;
        seen[nr][nc] = true;
        total += walk(nr, nc, steps + 1);
        seen[nr][nc] = false;
    }
    return total;
}
// [endregion]

int main() {
    cin >> h >> w >> L;
    int sr = 0, sc = 0, tr = 0, tc = 0;
    for (int r = 0; r < h; ++r) {
        cin >> g[r];
        for (int c = 0; c < w; ++c) { if (g[r][c] == 'S') { sr = r; sc = c; } if (g[r][c] == 'T') { tr = r; tc = c; } }
    }
    for (auto& row : dist) for (int& x : row) x = 1000;
    queue<pair<int, int>> q;                                // breadth-first search from T gives the distances
    dist[tr][tc] = 0; q.push({tr, tc});
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        static const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= h || nc < 0 || nc >= w || g[nr][nc] == '#' || dist[nr][nc] != 1000) continue;
            dist[nr][nc] = dist[r][c] + 1; q.push({nr, nc});
        }
    }
    seen[sr][sc] = true;
    if (dist[sr][sc] > L || (L - dist[sr][sc]) % 2) { puts("0"); return 0; }     // too far, or the wrong parity (checked once)
    printf("%lld\n", walk(sr, sc, 0));
}
