#include <bits/stdc++.h>
using namespace std;

// Filled cells stored row by row; start[r] says where row r begins.
int main() {
    int rows, cols, k, q;
    cin >> rows >> cols >> k >> q;
    vector<array<int, 3>> pts(k);
    for (auto& [r, c, v] : pts) cin >> r >> c >> v;
    vector<int> start(rows + 1, 0), col(k), value(k);
    for (auto& p : pts) ++start[p[0] + 1];
    for (int r = 0; r < rows; ++r) start[r + 1] += start[r];
    vector<int> put(start.begin(), start.end() - 1);
    for (auto& [r, c, v] : pts) { col[put[r]] = c; value[put[r]] = v; ++put[r]; }
    while (q--) {
        int r, c, ans = -1;
        cin >> r >> c;
        for (int i = start[r]; i < start[r + 1]; ++i) if (col[i] == c) ans = value[i];
        cout << ans << "\n";
    }
}
