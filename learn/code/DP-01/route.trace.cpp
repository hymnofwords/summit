#include <bits/stdc++.h>
using namespace std;
// Richest route right/down across a 3 x 4 grid.
int main() {
    vector<vector<int>> a = {{1, 2, -3, 4}, {-5, 6, 1, -2}, {2, -1, 5, 3}};
    int h = 3, w = 4;
    vector<vector<int>> best(h, vector<int>(w, 0));
    printf("grid:\n\n| 1 | 2 | -3 | 4 |\n|---:|---:|---:|---:|\n| -5 | 6 | 1 | -2 |\n| 2 | -1 | 5 | 3 |\n\n");
    for (int r = 0; r < h; ++r) for (int c = 0; c < w; ++c) {
        int before = 0;
        if (r > 0 && c > 0) before = max(best[r - 1][c], best[r][c - 1]); else if (r > 0) before = best[r - 1][c]; else if (c > 0) before = best[r][c - 1];
        best[r][c] = a[r][c] + before;
    }
    printf("best[r][c] = cell + the better of (above, left):\n\n| 1 | 3 | 0 | 4 |\n|---:|---:|---:|---:|\n");
    for (int r = 0; r < h; ++r) { if (r == 0) continue; printf("|"); for (int c = 0; c < w; ++c) printf(" %d |", best[r][c]); printf("\n"); }
    printf("\nBest route sum: %d. Route found by walking back from the corner:", best[h - 1][w - 1]);
    vector<pair<int, int>> path;
    int r = h - 1, c = w - 1;
    while (true) {
        path.push_back({r, c});
        if (r == 0 && c == 0) break;
        if (r == 0) --c; else if (c == 0) --r; else if (best[r - 1][c] >= best[r][c - 1]) --r; else --c;
    }
    reverse(path.begin(), path.end());
    for (auto [pr, pc] : path) printf(" (%d,%d)=%d", pr + 1, pc + 1, a[pr][pc]);
    printf("\n");
}
