#include <bits/stdc++.h>
using namespace std;
// A 3 x 4 grid: for every pair of rows, squash into one row of column sums, then find the best stretch of that row.
int main() {
    vector<vector<int>> g = {{1, -2, 3, -1}, {-4, 5, -6, 2}, {2, 2, -1, 3}};
    int n = 3, m = 4, best = INT_MIN;
    cout << "| rows | column sums | best stretch of the squashed row | sum |\n|---|---|---|---:|\n";
    for (int top = 0; top < n; ++top) {
        vector<int> col(m, 0);
        for (int bottom = top; bottom < n; ++bottom) {
            for (int c = 0; c < m; ++c) col[c] += g[bottom][c];
            int cur = 0, sb = INT_MIN, curStart = 0, bl = 0, br = 0;
            for (int c = 0; c < m; ++c) {
                if (cur <= 0) { cur = col[c]; curStart = c; } else cur += col[c];
                if (cur > sb) { sb = cur; bl = curStart; br = c; }
            }
            best = max(best, sb);
            cout << "| " << top << ".." << bottom << " | ";
            for (int c = 0; c < m; ++c) cout << col[c] << (c + 1 < m ? ", " : "");
            cout << " | columns " << bl << ".." << br << " | " << sb << " |\n";
        }
    }
    cout << "\nThe largest rectangle sum in the grid is " << best << ".\n";
}
