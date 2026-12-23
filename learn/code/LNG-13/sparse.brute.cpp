#include <bits/stdc++.h>
using namespace std;

int main() {
    int rows, cols, k, q;
    cin >> rows >> cols >> k >> q;
    vector<vector<int>> full(rows, vector<int>(cols, -1));
    while (k--) { int r, c, v; cin >> r >> c >> v; full[r][c] = v; }
    while (q--) { int r, c; cin >> r >> c; cout << full[r][c] << "\n"; }
}
