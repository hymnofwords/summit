// Largest lake, contest version: an explicit stack, and the grid is a flat array of flags.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int h, w;
    scanf("%d %d", &h, &w);
    vector<string> g(h);
    for (auto& row : g) { char buf[2048]; scanf("%s", buf); row = buf; }
    // [region snippet]
    const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};
    vector<vector<char>> seen(h, vector<char>(w, 0));
    int biggest = 0;
    for (int r0 = 0; r0 < h; ++r0)
        for (int c0 = 0; c0 < w; ++c0) {
            if (g[r0][c0] != '.' || seen[r0][c0]) continue;
            vector<pair<int, int>> stack = {{r0, c0}};
            seen[r0][c0] = 1;
            int size = 0;
            while (!stack.empty()) {
                auto [r, c] = stack.back();
                stack.pop_back();
                ++size;
                for (int d = 0; d < 4; ++d) {
                    int nr = r + DR[d], nc = c + DC[d];
                    if (nr < 0 || nr >= h || nc < 0 || nc >= w || g[nr][nc] != '.' || seen[nr][nc]) continue;
                    seen[nr][nc] = 1;
                    stack.push_back({nr, nc});
                }
            }
            biggest = max(biggest, size);
        }
    // [endregion]
    printf("%d\n", biggest);
}
