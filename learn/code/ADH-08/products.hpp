#pragma once
#include <vector>

// Fill an n x m table with +1 and -1 so that row i multiplies to row[i]
// and column j multiplies to col[j].
// [region solve]
bool fill_table(const std::vector<int>& row, const std::vector<int>& col,
                std::vector<std::vector<int>>& t) {
    int n = static_cast<int>(row.size()), m = static_cast<int>(col.size());
    int rows = 1, cols = 1;
    for (int x : row) rows *= x;
    for (int x : col) cols *= x;
    if (rows != cols) return false;          // both are the product of the whole table
    t.assign(n, std::vector<int>(m, 1));
    for (int i = 0; i + 1 < n; ++i) t[i][m - 1] = row[i];     // last column fixes rows
    for (int j = 0; j + 1 < m; ++j) t[n - 1][j] = col[j];     // last row fixes columns
    int corner = row[n - 1];
    for (int j = 0; j + 1 < m; ++j) corner *= t[n - 1][j];
    t[n - 1][m - 1] = corner;
    return true;
}
// [endregion]
