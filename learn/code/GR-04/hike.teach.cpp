// Cheapest hike, teaching version: Dijkstra on a grid of costs.
// Input: h w, then h rows of digits 1..9. Entering a cell costs its digit; the start cell costs nothing.
// Output: the smallest total cost of a walk from the top left to the bottom right cell, moving in four directions.
#include <iostream>
#include <queue>
#include <string>
#include <vector>
// [region solve]
long long cheapestHike(const std::vector<std::string>& grid) {
    int h = grid.size(), w = grid[0].size();
    const long long INF = 4e18;
    std::vector<long long> dist(h * w, INF);
    using Entry = std::pair<long long, int>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> heap;
    dist[0] = 0;
    heap.push({0, 0});
    const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
    while (!heap.empty()) {
        auto [d, cell] = heap.top();
        heap.pop();
        if (d > dist[cell]) continue;
        int r = cell / w, c = cell % w;
        for (int k = 0; k < 4; ++k) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nr >= h || nc < 0 || nc >= w) continue;
            long long nd = d + (grid[nr][nc] - '0');               // the price of the cell you step into
            if (nd < dist[nr * w + nc]) {
                dist[nr * w + nc] = nd;
                heap.push({nd, nr * w + nc});
            }
        }
    }
    return dist[h * w - 1];
}
// [endregion]

int main() {
    int h, w;
    std::cin >> h >> w;
    std::vector<std::string> grid(h);
    for (auto& row : grid) std::cin >> row;
    std::cout << cheapestHike(grid) << "\n";
}
