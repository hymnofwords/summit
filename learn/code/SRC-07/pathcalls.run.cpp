#include <bits/stdc++.h>
using namespace std;
// Counting walks of exactly L moves from S to T on a 6 by 6 board with a few walls: the number of calls with three kinds of pruning.
int h = 6, w = 6, L, tr = 2, tc = 2, dist[6][6];
string g[6] = {"S.....", ".###..", ".#T#..", ".#....", "......", "......"};
bool seen[6][6];
long long calls;
int mode;                                               // 0: none, 1: Manhattan distance, 2: true distance around the walls
long long walk(int r, int c, int steps) {
    ++calls;
    if (r == tr && c == tc) return steps == L;
    if (steps == L) return 0;
    int left = L - steps;
    if (mode == 1 && abs(r - tr) + abs(c - tc) > left) return 0;
    if (mode == 2 && dist[r][c] > left) return 0;
    static const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    long long t = 0;
    for (int d = 0; d < 4; ++d) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= h || nc < 0 || nc >= w || g[nr][nc] == '#' || seen[nr][nc]) continue;
        seen[nr][nc] = true; t += walk(nr, nc, steps + 1); seen[nr][nc] = false;
    }
    return t;
}
int main() {
    for (auto& row : dist) for (int& x : row) x = 1000;
    queue<pair<int, int>> q; dist[tr][tc] = 0; q.push({tr, tc});
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        static const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
        for (int d = 0; d < 4; ++d) { int nr = r + dr[d], nc = c + dc[d]; if (nr < 0 || nr >= h || nc < 0 || nc >= w || g[nr][nc] == '#' || dist[nr][nc] != 1000) continue; dist[nr][nc] = dist[r][c] + 1; q.push({nr, nc}); }
    }
    printf("The board is 6 by 6. S is the top left corner and T sits in a pocket of walls, two rows down and two columns right: the Manhattan distance is 4 but the shortest way around takes 8 moves.\n\n");
    printf("| L | paths | calls, no pruning | calls, Manhattan distance | calls, distance around the walls |\n|---:|---:|---:|---:|---:|\n");
    for (int len : {8, 10, 12, 14}) {
        L = len; long long ans = 0, c[3];
        for (mode = 0; mode < 3; ++mode) { memset(seen, 0, sizeof seen); seen[0][0] = true; calls = 0; long long r = walk(0, 0, 0); c[mode] = calls; if (mode == 0) ans = r; else if (r != ans) printf("MISMATCH\n"); }
        printf("| %d | %lld | %lld | %lld | %lld |\n", L, ans, c[0], c[1], c[2]);
    }
}
