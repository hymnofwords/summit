#include <bits/stdc++.h>
using namespace std;
// A 4 x 5 board and three sheets: rows 1..3 x columns 1..4, rows 2..4 x columns 2..5, and rows 3..4 x columns 1..2 (1-based).
int main() {
    int n = 4, m = 5;
    vector<array<int, 4>> sheets = {{1, 1, 3, 4}, {2, 2, 4, 5}, {3, 1, 4, 2}};
    vector<vector<int>> d(n + 2, vector<int>(m + 2, 0));
    for (auto [r1, c1, r2, c2] : sheets) { ++d[r1][c1]; --d[r1][c2 + 1]; --d[r2 + 1][c1]; ++d[r2 + 1][c2 + 1]; }
    cout << "The difference table after the twelve writes (rows 1..5, columns 1..6; the last row and column are spares):\n\n| | c1 | c2 | c3 | c4 | c5 | c6 |\n|---|---:|---:|---:|---:|---:|---:|\n";
    for (int i = 1; i <= n + 1; ++i) { cout << "| r" << i; for (int j = 1; j <= m + 1; ++j) cout << " | " << d[i][j]; cout << " |\n"; }
    vector<vector<int>> a(n + 2, vector<int>(m + 2, 0));
    for (int i = 1; i <= n; ++i) for (int j = 1; j <= m; ++j) a[i][j] = d[i][j] + a[i - 1][j] + a[i][j - 1] - a[i - 1][j - 1];
    cout << "\nAfter the 2D running total, every cell holds the number of sheets over it:\n\n| | c1 | c2 | c3 | c4 | c5 |\n|---|---:|---:|---:|---:|---:|\n";
    int atLeast2 = 0;
    for (int i = 1; i <= n; ++i) { cout << "| r" << i; for (int j = 1; j <= m; ++j) { cout << " | " << a[i][j]; atLeast2 += a[i][j] >= 2; } cout << " |\n"; }
    cout << "\nCells covered by at least two sheets: " << atLeast2 << ".\n";
}
