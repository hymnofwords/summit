#include <bits/stdc++.h>
using namespace std;
// Flood fill on a 400 by 400 grid where each cell is water with probability p: how many lakes, and how large is the largest?
int main() {
    int h = 400, w = 400; mt19937_64 rng(11);
    printf("| share of water cells | water cells | lakes | largest lake | largest lake as share of all water |\n|---:|---:|---:|---:|---:|\n");
    for (int pct : {30, 45, 55, 59, 63, 75}) {
        vector<string> g(h, string(w, '#'));
        for (auto& row : g) for (auto& ch : row) if ((int)(rng() % 100) < pct) ch = '.';
        int water = 0; for (auto& row : g) for (char ch : row) water += ch == '.';
        const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};
        int lakes = 0, biggest = 0;
        for (int r = 0; r < h; ++r) for (int c = 0; c < w; ++c) if (g[r][c] == '.') {
            vector<pair<int, int>> st = {{r, c}}; g[r][c] = '*'; int size = 0; ++lakes;
            while (!st.empty()) { auto [cr, cc] = st.back(); st.pop_back(); ++size;
                for (int d = 0; d < 4; ++d) { int nr = cr + DR[d], nc = cc + DC[d]; if (nr < 0 || nr >= h || nc < 0 || nc >= w || g[nr][nc] != '.') continue; g[nr][nc] = '*'; st.push_back({nr, nc}); } }
            biggest = max(biggest, size);
        }
        printf("| %d%% | %d | %d | %d | %.1f%% |\n", pct, water, lakes, biggest, 100.0 * biggest / water);
    }
}
