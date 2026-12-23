// Signposts, teaching version: 0-1 breadth-first search on a grid with a deque.
// Input: h w, then h rows of w characters from U D L R: the signpost in each cell.
// A step to a neighbouring cell costs 0 if it goes the way the signpost of the cell you stand on points, and 1 otherwise.
// Output: the least total cost to go from the top left cell to the bottom right cell.
#include <deque>
#include <iostream>
#include <string>
#include <vector>
// [region solve]
int cheapestWalk(const std::vector<std::string>& grid) {
    int h = grid.size(), w = grid[0].size();
    const char NAME[4] = {'U', 'D', 'L', 'R'};
    const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};
    const int INF = 1e9;
    std::vector<int> dist(h * w, INF);
    std::deque<int> dq = {0};
    dist[0] = 0;
    while (!dq.empty()) {
        int v = dq.front();
        dq.pop_front();
        int r = v / w, c = v % w;
        for (int d = 0; d < 4; ++d) {
            int nr = r + DR[d], nc = c + DC[d];
            if (nr < 0 || nr >= h || nc < 0 || nc >= w) continue;
            int cost = grid[r][c] == NAME[d] ? 0 : 1;
            if (dist[v] + cost < dist[nr * w + nc]) {          // a strictly better distance: record it and queue the cell
                dist[nr * w + nc] = dist[v] + cost;
                if (cost == 0) dq.push_front(nr * w + nc);      // a free step stays at the same distance: go to the front
                else dq.push_back(nr * w + nc);                 // a paid step is one level further: go to the back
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
    std::cout << cheapestWalk(grid) << "\n";
}
