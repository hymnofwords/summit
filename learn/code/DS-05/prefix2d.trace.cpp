#include <bits/stdc++.h>
using namespace std;
// A 3 x 4 grid: the table of rectangle sums from the top-left corner, and one rectangle read off it.
int main() {
    vector<vector<int>> g = {{3, 1, 4, 1}, {5, 9, 2, 6}, {5, 3, 5, 8}};
    int n = 3, m = 4;
    vector<vector<int>> pre(n + 1, vector<int>(m + 1, 0));
    cout << "The grid:\n\n| row | c0 | c1 | c2 | c3 |\n|---:|---:|---:|---:|---:|\n";
    for (int i = 0; i < n; ++i) { cout << "| r" << i; for (int j = 0; j < m; ++j) cout << " | " << g[i][j]; cout << " |\n"; }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) pre[i][j] = pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1] + g[i - 1][j - 1];
    cout << "\nThe table `pre` (row 0 and column 0 are the zero border):\n\n| pre | j=0 | j=1 | j=2 | j=3 | j=4 |\n|---:|---:|---:|---:|---:|---:|\n";
    for (int i = 0; i <= n; ++i) { cout << "| i=" << i; for (int j = 0; j <= m; ++j) cout << " | " << pre[i][j]; cout << " |\n"; }
    int r1 = 1, c1 = 1, r2 = 2, c2 = 3;
    cout << "\nThe rectangle in rows " << r1 << ".." << r2 << " and columns " << c1 << ".." << c2 << ":\n\n";
    cout << "- big corner `pre[" << r2 + 1 << "][" << c2 + 1 << "]` = " << pre[r2 + 1][c2 + 1] << "\n";
    cout << "- strip above `pre[" << r1 << "][" << c2 + 1 << "]` = " << pre[r1][c2 + 1] << "\n";
    cout << "- strip on the left `pre[" << r2 + 1 << "][" << c1 << "]` = " << pre[r2 + 1][c1] << "\n";
    cout << "- corner counted twice `pre[" << r1 << "][" << c1 << "]` = " << pre[r1][c1] << "\n";
    int s = pre[r2 + 1][c2 + 1] - pre[r1][c2 + 1] - pre[r2 + 1][c1] + pre[r1][c1];
    cout << "\nSum = " << pre[r2 + 1][c2 + 1] << " - " << pre[r1][c2 + 1] << " - " << pre[r2 + 1][c1] << " + " << pre[r1][c1] << " = " << s << ".\n";
    int direct = 0;
    for (int i = r1; i <= r2; ++i) for (int j = c1; j <= c2; ++j) direct += g[i][j];
    cout << "Adding the six cells directly also gives " << direct << ".\n";
}
