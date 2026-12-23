// Longest snake walk, teaching version.
// Input: h and w (1 <= h, w <= 6), then h lines of w characters: '.' open, '#' wall, 'S' start (exactly one).
// Output: the largest number of moves of a walk that starts at S, moves up, down, left or right, and never visits a cell twice.
#include <iostream>
#include <string>
#include <utility>
#include <vector>

// [region solve]
int h, w, best = 0;
std::string grid[6];
bool used[6][6];                        // cells on the current walk, plus walls
const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};

// The number of free cells that the head can still reach without crossing the walk (the head itself is not counted).
int reachable(int r0, int c0) {
    bool mark[6][6] = {};
    std::vector<std::pair<int, int>> stack = {{r0, c0}};
    mark[r0][c0] = true;
    int count = 0;
    while (!stack.empty()) {
        auto [r, c] = stack.back();
        stack.pop_back();
        for (int d = 0; d < 4; ++d) {
            int nr = r + DR[d], nc = c + DC[d];
            if (nr < 0 || nr >= h || nc < 0 || nc >= w || used[nr][nc] || mark[nr][nc]) continue;
            mark[nr][nc] = true;
            ++count;
            stack.push_back({nr, nc});
        }
    }
    return count;
}

void walk(int r, int c, int steps) {
    if (steps > best) best = steps;
    // Bound: even if the walk could still visit every cell that is reachable, it would not beat the best so far.
    if (steps + reachable(r, c) <= best) return;
    for (int d = 0; d < 4; ++d) {
        int nr = r + DR[d], nc = c + DC[d];
        if (nr < 0 || nr >= h || nc < 0 || nc >= w || used[nr][nc]) continue;
        used[nr][nc] = true;
        walk(nr, nc, steps + 1);
        used[nr][nc] = false;
    }
}
// [endregion]

int main() {
    std::cin >> h >> w;
    int sr = 0, sc = 0;
    for (int r = 0; r < h; ++r) {
        std::cin >> grid[r];
        for (int c = 0; c < w; ++c) {
            if (grid[r][c] == 'S') { sr = r; sc = c; }
            if (grid[r][c] == '#') used[r][c] = true;
        }
    }
    used[sr][sc] = true;
    walk(sr, sc, 0);
    std::cout << best << "\n";
}
