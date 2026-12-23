#include <bits/stdc++.h>
using namespace std;
// A 4 x 5 flower bed, its prefix table, and one 2 x 2 square read from four corners.
int main() {
    vector<string> g = {"10110", "01100", "11011", "00101"};
    int n = 4, m = 5;
    vector<vector<int>> p(n + 1, vector<int>(m + 1));
    for (int i = 1; i <= n; ++i) for (int j = 1; j <= m; ++j) p[i][j] = p[i-1][j] + p[i][j-1] - p[i-1][j-1] + (g[i-1][j-1] == '1');
    cout << "The grid (1 = flower):\n\n| row | 1 | 2 | 3 | 4 | 5 |\n|---:|:-:|:-:|:-:|:-:|:-:|\n";
    for (int i = 0; i < n; ++i) { cout << "| " << i + 1; for (int j = 0; j < m; ++j) cout << " | " << g[i][j]; cout << " |\n"; }
    cout << "\nThe prefix table pre[i][j] (flowers in the top-left i x j rectangle):\n\n| i \\ j | 0 | 1 | 2 | 3 | 4 | 5 |\n|---:|---:|---:|---:|---:|---:|---:|\n";
    for (int i = 0; i <= n; ++i) { cout << "| " << i; for (int j = 0; j <= m; ++j) cout << " | " << p[i][j]; cout << " |\n"; }
    int i = 3, j = 4, s = 2;
    cout << "\nThe 2 x 2 square with bottom-right corner at row 3, column 4 (rows 2-3, columns 3-4):\n\n";
    cout << "pre[3][4] - pre[1][4] - pre[3][2] + pre[1][2] = " << p[i][j] << " - " << p[i-s][j] << " - " << p[i][j-s] << " + " << p[i-s][j-s]
         << " = " << p[i][j] - p[i-s][j] - p[i][j-s] + p[i-s][j-s] << "\n";
}
