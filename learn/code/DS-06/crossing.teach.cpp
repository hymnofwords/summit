// Last dry crossing, teaching version: let the water go down instead of up.
// Input: h w, then h rows of w numbers: the day each cell floods (all different, 1..h*w).
// A cell is dry after day t if its number is greater than t. Output: the largest t (0 <= t <= h*w) such that on day t
// there is a path of dry cells, moving up, down, left or right, from the first row to the last row.
#include <iostream>
#include <numeric>
#include <vector>
// [region solve]
struct DSU {
    std::vector<int> parent;
    explicit DSU(int n) : parent(n) { std::iota(parent.begin(), parent.end(), 0); }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
    void unite(int a, int b) { parent[find(a)] = find(b); }
};

int lastDryDay(int h, int w, const std::vector<std::vector<int>>& day) {
    int cells = h * w, top = cells, bottom = cells + 1;      // two extra nodes stand for "the first row" and "the last row"
    std::vector<int> at(cells + 1);                          // at[d] = cell that floods on day d
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c) at[day[r][c]] = r * w + c;
    std::vector<bool> dry(cells, false);
    DSU dsu(cells + 2);
    const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    for (int d = cells; d >= 1; --d) {                       // cells with day >= d are dry on day d-1
        int cell = at[d], r = cell / w, c = cell % w;
        dry[cell] = true;
        if (r == 0) dsu.unite(cell, top);
        if (r == h - 1) dsu.unite(cell, bottom);
        for (int k = 0; k < 4; ++k) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nr >= h || nc < 0 || nc >= w || !dry[nr * w + nc]) continue;
            dsu.unite(cell, nr * w + nc);
        }
        if (dsu.find(top) == dsu.find(bottom)) return d - 1;
    }
    return 0;                                                // not reached: with every cell dry a path exists
}
// [endregion]

int main() {
    int h, w;
    std::cin >> h >> w;
    std::vector<std::vector<int>> day(h, std::vector<int>(w));
    for (auto& row : day)
        for (int& x : row) std::cin >> x;
    std::cout << lastDryDay(h, w, day) << "\n";
}
