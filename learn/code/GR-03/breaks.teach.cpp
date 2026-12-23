// Walls you may break, teaching version: breadth-first search over states (row, column, breaks used so far).
// Input: h w k, then h rows of w characters, '.' open and '#' wall. The top left and bottom right cells are open.
// You walk to the four neighbours. Stepping into a wall cell costs one of your k breaks; open cells are free.
// Output: the fewest steps from the top left to the bottom right cell, or -1 if it cannot be done with k breaks.
#include <iostream>
#include <string>
#include <vector>
// [region solve]
int fewestSteps(const std::vector<std::string>& grid, int k) {
    int h = grid.size(), w = grid[0].size();
    // state (r, c, used) is stored at index (r * w + c) * (k + 1) + used
    std::vector<int> dist(h * w * (k + 1), -1), queue;
    auto id = [&](int r, int c, int used) { return (r * w + c) * (k + 1) + used; };
    dist[id(0, 0, 0)] = 0;
    queue.push_back(id(0, 0, 0));
    const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};
    for (size_t head = 0; head < queue.size(); ++head) {
        int s = queue[head], used = s % (k + 1), cell = s / (k + 1), r = cell / w, c = cell % w;
        if (r == h - 1 && c == w - 1) return dist[s];            // the first arrival, with any number of breaks, is the shortest
        for (int d = 0; d < 4; ++d) {
            int nr = r + DR[d], nc = c + DC[d];
            if (nr < 0 || nr >= h || nc < 0 || nc >= w) continue;
            int nu = used + (grid[nr][nc] == '#');
            if (nu > k) continue;                                // no breaks left
            int j = id(nr, nc, nu);
            if (dist[j] == -1) { dist[j] = dist[s] + 1; queue.push_back(j); }
        }
    }
    return -1;
}
// [endregion]

int main() {
    int h, w, k;
    std::cin >> h >> w >> k;
    std::vector<std::string> grid(h);
    for (auto& row : grid) std::cin >> row;
    std::cout << fewestSteps(grid, k) << "\n";
}
