#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

// [region solve]
using Cell = pair<int, int>;            // (row, column), both from 0
using Domino = pair<Cell, Cell>;

// A closed tour of an R x C board, R even and C >= 2: along the top edge, snake
// through columns 1..C-1, then come home up column 0.
vector<Cell> tour(int R, int C) {
    vector<Cell> path;
    for (int r = 0; r < R; ++r)
        for (int k = 1; k < C; ++k)
            path.push_back({r, r % 2 == 0 ? k : C - k});   // left to right, then back
    for (int r = R - 1; r >= 0; --r) path.push_back({r, 0});
    return path;
}

bool solve(int R, int C, Cell a, Cell b, vector<Domino>& out) {
    out.clear();
    if (R % 2 == 1 && C % 2 == 1) return false;            // an odd number of cells
    if (a == b) return false;
    if ((a.first + a.second) % 2 == (b.first + b.second) % 2) return false;  // same colour
    bool flip = R % 2 == 1;                                // make the even side the rows
    if (flip) { swap(R, C); swap(a.first, a.second); swap(b.first, b.second); }
    vector<Cell> path = tour(R, C);
    int n = static_cast<int>(path.size()), start = 0;
    while (path[start] != a) ++start;
    Cell held;
    bool holding = false;
    for (int step = 1; step < n; ++step) {                 // walk the tour from just after a
        Cell cell = path[(start + step) % n];
        if (cell == b) continue;                           // b is a hole too
        if (!holding) { held = cell; holding = true; continue; }
        Cell x = held, y = cell;
        if (flip) { swap(x.first, x.second); swap(y.first, y.second); }
        out.push_back({x, y});
        holding = false;
    }
    return true;
}
// [endregion]

#ifndef NO_MAIN
// [region main]
int main() {
    int R, C;
    Cell a, b;
    cin >> R >> C >> a.first >> a.second >> b.first >> b.second;
    --a.first; --a.second; --b.first; --b.second;
    vector<Domino> out;
    if (!solve(R, C, a, b, out)) { cout << "NO\n"; return 0; }
    cout << "YES\n";
    for (auto [x, y] : out)
        cout << x.first + 1 << ' ' << x.second + 1 << ' ' << y.first + 1 << ' ' << y.second + 1 << '\n';
}
// [endregion]
#endif
