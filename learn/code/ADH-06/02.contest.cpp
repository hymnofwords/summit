#include <bits/stdc++.h>
using namespace std;

// [region solve]
using Cell = pair<int, int>;
using Domino = pair<Cell, Cell>;

// O(R*C). Number the tour positions; pair them inside the two arcs between the holes.
bool solve(int R, int C, Cell a, Cell b, vector<Domino>& out) {
    out.clear();
    if ((R * C) % 2 || (a.first + a.second + b.first + b.second) % 2 == 0) return false;
    bool flip = R % 2;
    int H = flip ? C : R, W = flip ? R : C;
    vector<Cell> p;
    for (int r = 0; r < H; ++r)
        for (int k = 1; k < W; ++k) p.push_back({r, r % 2 ? W - k : k});
    for (int r = H - 1; r >= 0; --r) p.push_back({r, 0});
    if (flip) for (auto& [r, c] : p) swap(r, c);
    int n = H * W;
    int i = int(ranges::find(p, a) - p.begin()), j = int(ranges::find(p, b) - p.begin());
    for (auto [from, to] : {pair{i, j}, pair{j, i}})
        for (int k = (from + 1) % n; k != to; k = (k + 2) % n) out.push_back({p[k], p[(k + 1) % n]});
    return true;
}
// [endregion]

#ifndef NO_MAIN
int main() {
    int R, C;
    Cell a, b;
    cin >> R >> C >> a.first >> a.second >> b.first >> b.second;
    --a.first, --a.second, --b.first, --b.second;
    vector<Domino> out;
    if (!solve(R, C, a, b, out)) { puts("NO"); return 0; }
    puts("YES");
    for (auto [x, y] : out) printf("%d %d %d %d\n", x.first + 1, x.second + 1, y.first + 1, y.second + 1);
}
#endif
