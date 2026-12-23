// Enclosed water, contest version: pad the grid with a ring of water so that one fill from a corner covers the whole border.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int h, w;
    scanf("%d %d", &h, &w);
    vector<string> g(h + 2, string(w + 2, '.'));                  // the ring around the grid is "outside"
    for (int r = 1; r <= h; ++r) { char buf[2048]; scanf("%s", buf); for (int c = 1; c <= w; ++c) g[r][c] = buf[c - 1]; }
    // [region snippet]
    const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};
    vector<vector<char>> outside(h + 2, vector<char>(w + 2, 0));
    vector<pair<int, int>> stack = {{0, 0}};
    outside[0][0] = 1;
    while (!stack.empty()) {
        auto [r, c] = stack.back();
        stack.pop_back();
        for (int d = 0; d < 4; ++d) {
            int nr = r + DR[d], nc = c + DC[d];
            if (nr < 0 || nr > h + 1 || nc < 0 || nc > w + 1 || g[nr][nc] != '.' || outside[nr][nc]) continue;
            outside[nr][nc] = 1;
            stack.push_back({nr, nc});
        }
    }
    int count = 0;
    for (int r = 1; r <= h; ++r)
        for (int c = 1; c <= w; ++c)
            if (g[r][c] == '.' && !outside[r][c]) ++count;
    // [endregion]
    printf("%d\n", count);
}
