// Reference for grid.*: a different method for each answer.
// Transpose pulls each answer cell from the source; rotation = transpose, then reverse every row;
// mirror builds each row backwards into a new grid.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int R, C; cin >> R >> C;
    vector<vector<int>> g(R, vector<int>(C));
    for (auto& row : g) for (auto& x : row) cin >> x;
    vector<vector<int>> t(C, vector<int>(R));
    for (int i = 0; i < C; i++) for (int j = 0; j < R; j++) t[i][j] = g[j][i];
    auto rot = t;
    for (auto& row : rot) reverse(row.begin(), row.end());
    vector<vector<int>> m;
    for (int r = 0; r < R; r++) { vector<int> row; for (int c = C - 1; c >= 0; c--) row.push_back(g[r][c]); m.push_back(row); }
    auto pr = [](const vector<vector<int>>& x) { for (auto& row : x) { for (size_t k = 0; k < row.size(); k++) cout << row[k] << (k + 1 < row.size() ? " " : "\n"); } };
    pr(t); cout << "\n"; pr(rot); cout << "\n"; pr(m);
}
