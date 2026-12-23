// Sheets of glass, teaching version.
// Input: n m q t, then q rectangles r1 c1 r2 c2 (1-based, inclusive). Each sheet covers a rectangle of an n x m board.
// Output: the number of cells covered by at least t sheets.
#include <array>
#include <iostream>
#include <vector>

// [region solve]
int cellsCoveredAtLeast(int n, int m, const std::vector<std::array<int, 4>>& sheets, int t) {
    std::vector<std::vector<int>> d(n + 2, std::vector<int>(m + 2, 0));   // the 2D difference array, one spare row and column
    for (auto [r1, c1, r2, c2] : sheets) {       // four writes per sheet, whatever its size
        ++d[r1][c1];
        --d[r1][c2 + 1];
        --d[r2 + 1][c1];
        ++d[r2 + 1][c2 + 1];
    }
    int count = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) {
            d[i][j] += d[i - 1][j] + d[i][j - 1] - d[i - 1][j - 1];      // now d[i][j] is the number of sheets over the cell
            if (d[i][j] >= t) ++count;
        }
    return count;
}
// [endregion]

int main() {
    int n, m, q, t;
    std::cin >> n >> m >> q >> t;
    std::vector<std::array<int, 4>> sheets(q);
    for (auto& s : sheets) std::cin >> s[0] >> s[1] >> s[2] >> s[3];
    std::cout << cellsCoveredAtLeast(n, m, sheets, t) << "\n";
}
