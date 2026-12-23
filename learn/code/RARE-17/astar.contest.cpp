#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// cheapest walk from the top-left to the bottom-right cell; entering a digit cell costs that digit
long long cheapestRoute(const vector<string>& grid) {
    int rows = grid.size(), cols = grid[0].size();
    auto guess = [&](int r, int c) { return (long long)(rows - 1 - r) + (cols - 1 - c); };   // every step costs >= 1
    vector<long long> best(rows * cols, LLONG_MAX);
    using Item = tuple<long long, long long, int>;                // (f = g + h, g, cell)
    priority_queue<Item, vector<Item>, greater<>> open;
    best[0] = 0;
    open.push({guess(0, 0), 0, 0});
    while (!open.empty()) {
        auto [f, g, cell] = open.top();
        open.pop();
        if (g > best[cell]) continue;                             // an outdated copy
        int r = cell / cols, c = cell % cols;
        if (r == rows - 1 && c == cols - 1) return g;             // safe: h never overestimates
        const int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || grid[nr][nc] == '#') continue;
            long long next = g + (grid[nr][nc] - '0');
            if (next < best[nr * cols + nc]) {
                best[nr * cols + nc] = next;
                open.push({next + guess(nr, nc), next, nr * cols + nc});
            }
        }
    }
    return -1;
}
// [endregion]
int main() {
    int rows, cols;
    cin >> rows >> cols;
    vector<string> grid(rows);
    for (auto& s : grid) cin >> s;
    cout << cheapestRoute(grid) << "\n";
}
