#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// tile a 2^k board with one missing cell using L-shaped pieces of three cells
void tile(vector<vector<int>>& g, int top, int left, int size, int hr, int hc, int& id) {
    if (size == 1) return;
    int half = size / 2, piece = ++id;
    for (int q = 0; q < 4; ++q) {
        int r = top + (q / 2) * half, c = left + (q % 2) * half;
        bool hasHole = hr >= r && hr < r + half && hc >= c && hc < c + half;
        int cr = top + half - 1 + q / 2, cc = left + half - 1 + q % 2;       // quadrant's corner at the centre
        if (!hasHole) g[cr][cc] = piece;                                     // one cell of the central piece
    }
    for (int q = 0; q < 4; ++q) {
        int r = top + (q / 2) * half, c = left + (q % 2) * half;
        bool hasHole = hr >= r && hr < r + half && hc >= c && hc < c + half;
        int cr = top + half - 1 + q / 2, cc = left + half - 1 + q % 2;
        tile(g, r, c, half, hasHole ? hr : cr, hasHole ? hc : cc, id);       // every quadrant has one hole
    }
}
// [endregion]
int main() {
    int k, hr, hc, id = 0;
    cin >> k >> hr >> hc;
    int n = 1 << k;
    vector<vector<int>> g(n, vector<int>(n, 0));
    tile(g, 0, 0, n, hr, hc, id);
    map<int, vector<pair<int, int>>> cells;
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c)
            if (g[r][c]) cells[g[r][c]].push_back({r, c});
    bool ok = g[hr][hc] == 0 && (int)cells.size() * 3 == n * n - 1;
    for (auto& [p, v] : cells) {
        ok &= v.size() == 3;
        set<int> rs, cs;
        for (auto [r, c] : v) rs.insert(r), cs.insert(c);
        ok &= rs.size() == 2 && cs.size() == 2 && *rs.rbegin() - *rs.begin() == 1 && *cs.rbegin() - *cs.begin() == 1;
    }
    cout << (ok ? "YES" : "BAD") << "\n";
}
