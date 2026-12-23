#include <bits/stdc++.h>
using namespace std;

// [region snippet]
using Grid = vector<vector<int>>;
// Usage: Grid r = rotateCW(g);   g is R x C, the result is C x R.
Grid rotateCW(const Grid& g) {
    int R = g.size(), C = g[0].size();
    Grid res(C, vector<int>(R));
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) res[c][R - 1 - r] = g[r][c];
    return res;
}
Grid transposeOf(const Grid& g) {
    int R = g.size(), C = g[0].size();
    Grid res(C, vector<int>(R));
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) res[c][r] = g[r][c];
    return res;
}
void mirrorLR(Grid& g) { for (auto& row : g) reverse(row.begin(), row.end()); }
// [endregion]

void print(const Grid& g) {
    for (auto& row : g)
        for (size_t c = 0; c < row.size(); c++) cout << row[c] << (c + 1 < row.size() ? ' ' : '\n');
}

int main() {
    int R, C;
    cin >> R >> C;
    Grid g(R, vector<int>(C));
    for (auto& row : g) for (auto& x : row) cin >> x;
    print(transposeOf(g));
    cout << '\n';
    print(rotateCW(g));
    cout << '\n';
    mirrorLR(g);
    print(g);
}
