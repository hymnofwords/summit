#pragma once
#include <algorithm>
#include <climits>
#include <vector>

// [region update]
struct MinGrid {                          // rows n, columns m; both at least 1
    int n, m;
    std::vector<std::vector<int>> t;      // t[row node][column node]

    MinGrid(int rows, int cols)
        : n(rows), m(cols), t(2 * rows, std::vector<int>(2 * cols, INT_MAX)) {}

    void set(int r, int c, int v) {
        int i = r + n;
        t[i][c + m] = v;                                   // the one real cell
        for (int j = (c + m) / 2; j >= 1; j /= 2)          // repair its row
            t[i][j] = std::min(t[i][2 * j], t[i][2 * j + 1]);
        for (i /= 2; i >= 1; i /= 2)                       // repair each row above
            for (int j = c + m; j >= 1; j /= 2)
                t[i][j] = std::min(t[2 * i][j], t[2 * i + 1][j]);
    }
// [endregion]
// [region query]
    int inRow(int i, int c1, int c2) const {               // columns [c1, c2] of one row node
        int best = INT_MAX;
        for (int a = c1 + m, b = c2 + m + 1; a < b; a /= 2, b /= 2) {
            if (a % 2 == 1) best = std::min(best, t[i][a++]);
            if (b % 2 == 1) best = std::min(best, t[i][--b]);
        }
        return best;
    }
    int query(int r1, int r2, int c1, int c2) const {      // inclusive rectangle
        int best = INT_MAX;
        for (int a = r1 + n, b = r2 + n + 1; a < b; a /= 2, b /= 2) {
            if (a % 2 == 1) best = std::min(best, inRow(a++, c1, c2));
            if (b % 2 == 1) best = std::min(best, inRow(--b, c1, c2));
        }
        return best;
    }
};
// [endregion]
