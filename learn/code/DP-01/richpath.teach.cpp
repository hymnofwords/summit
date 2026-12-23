// Richest route across a grid, teaching version.
// Input: h and w, then h rows of w integers (they may be negative). Start in the top-left cell, finish in the
// bottom-right cell, moving only right or down. Output the largest possible sum of the cells you step on
// (both end cells included).
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
long long richestRoute(const vector<vector<long long>>& cell) {
    int h = (int)cell.size(), w = (int)cell[0].size();
    // best[r][c] = largest sum of a route from the top-left cell to cell (r, c)
    vector<vector<long long>> best(h, vector<long long>(w, 0));
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c) {
            long long before = 0;
            if (r > 0 && c > 0) before = max(best[r - 1][c], best[r][c - 1]);    // arrive from above or from the left
            else if (r > 0) before = best[r - 1][c];
            else if (c > 0) before = best[r][c - 1];
            best[r][c] = cell[r][c] + before;
        }
    return best[h - 1][w - 1];
}
// [endregion]

int main() {
    int h, w;
    cin >> h >> w;
    vector<vector<long long>> cell(h, vector<long long>(w));
    for (auto& row : cell) for (auto& x : row) cin >> x;
    cout << richestRoute(cell) << "\n";
}
