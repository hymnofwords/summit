// Dark corners, teaching version: multi-source breadth-first search on a grid.
// Input: h w, then h rows of w characters: '#' wall, '.' open floor, 'L' a lamp (also open floor).
// Light spreads one step per minute to the four neighbours that are open. Output: two numbers, the largest number of minutes
// any lit cell had to wait, and how many open cells no lamp can ever reach. (With no lamp, print 0 and the number of open cells.)
#include <iostream>
#include <string>
#include <vector>
// [region solve]
// Distance from the nearest lamp to every cell; -1 for walls and for cells no lamp reaches.
std::vector<int> lampDistances(const std::vector<std::string>& grid) {
    int h = grid.size(), w = grid[0].size();
    std::vector<int> dist(h * w, -1), queue;
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c)
            if (grid[r][c] == 'L') { dist[r * w + c] = 0; queue.push_back(r * w + c); }   // every lamp starts in the queue at distance 0
    const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};
    for (size_t head = 0; head < queue.size(); ++head) {
        int r = queue[head] / w, c = queue[head] % w;
        for (int d = 0; d < 4; ++d) {
            int nr = r + DR[d], nc = c + DC[d];
            if (nr < 0 || nr >= h || nc < 0 || nc >= w) continue;
            if (grid[nr][nc] == '#' || dist[nr * w + nc] != -1) continue;
            dist[nr * w + nc] = dist[queue[head]] + 1;
            queue.push_back(nr * w + nc);
        }
    }
    return dist;
}
// [endregion]

int main() {
    int h, w;
    std::cin >> h >> w;
    std::vector<std::string> grid(h);
    for (auto& row : grid) std::cin >> row;
    std::vector<int> dist = lampDistances(grid);
    int worst = 0, dark = 0;
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c) {
            if (grid[r][c] == '#') continue;
            if (dist[r * w + c] == -1) ++dark;
            else worst = std::max(worst, dist[r * w + c]);
        }
    std::cout << worst << " " << dark << "\n";
}
