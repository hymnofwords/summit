#include <bits/stdc++.h>
using namespace std;
// Open square grids with a few rocks: the true shortest way from the top left corner to the bottom right corner (breadth-first)
// against the way a depth-first search finds first (neighbours tried in the order up, down, left, right).
int main() {
    mt19937_64 rng(5);
    const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};
    printf("| grid | rocks | shortest way (moves) | way found first by depth-first search | how many times longer |\n|:---|---:|---:|---:|---:|\n");
    for (int side : {10, 50, 150, 400}) for (int rocks : {0, 10}) {
        int h = side, w = side;
        vector<string> g(h, string(w, '.'));
        for (int r = 0; r < h; ++r) for (int c = 0; c < w; ++c) if ((int)(rng() % 100) < rocks) g[r][c] = '#';
        g[0][0] = g[h - 1][w - 1] = '.';
        vector<int> dist(h * w, -1), q = {0}; dist[0] = 0;
        for (size_t head = 0; head < q.size(); ++head) { int r = q[head] / w, c = q[head] % w;
            for (int d = 0; d < 4; ++d) { int nr = r + DR[d], nc = c + DC[d]; if (nr < 0 || nr >= h || nc < 0 || nc >= w || g[nr][nc] == '#' || dist[nr * w + nc] != -1) continue; dist[nr * w + nc] = dist[q[head]] + 1; q.push_back(nr * w + nc); } }
        vector<char> seen(h * w, 0); vector<int> next(h * w, 0), path = {0}; seen[0] = 1; long long found = -1;
        while (!path.empty()) { int v = path.back(); if (v == h * w - 1) { found = (long long)path.size() - 1; break; }
            if (next[v] < 4) { int d = next[v]++; int nr = v / w + DR[d], nc = v % w + DC[d]; if (nr < 0 || nr >= h || nc < 0 || nc >= w || g[nr][nc] == '#' || seen[nr * w + nc]) continue; seen[nr * w + nc] = 1; path.push_back(nr * w + nc); } else path.pop_back(); }
        printf("| %d by %d | %d%% | %d | %lld | %.1f |\n", h, w, rocks, dist[h * w - 1], found, (double)found / dist[h * w - 1]);
    }
}
