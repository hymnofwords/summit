// Enclosed water, teaching version: flood in from the border instead of out from every cell.
// Input: h w, then h rows of w characters: '.' is water, '#' is rock.
// Output: the number of water cells from which no sequence of moves (up, down, left, right, through water) reaches the border of the grid.
#include <iostream>
#include <string>
#include <vector>
// [region solve]
const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};

int enclosedCells(const std::vector<std::string>& g) {
    int h = (int)g.size(), w = (int)g[0].size();
    std::vector<std::vector<char>> open(h, std::vector<char>(w, 0));   // open[r][c] = can reach the border
    std::vector<std::pair<int, int>> stack;
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c)
            if ((r == 0 || r == h - 1 || c == 0 || c == w - 1) && g[r][c] == '.') { open[r][c] = 1; stack.push_back({r, c}); }
    while (!stack.empty()) {
        auto [r, c] = stack.back();
        stack.pop_back();
        for (int d = 0; d < 4; ++d) {
            int nr = r + DR[d], nc = c + DC[d];
            if (nr < 0 || nr >= h || nc < 0 || nc >= w || g[nr][nc] != '.' || open[nr][nc]) continue;
            open[nr][nc] = 1;
            stack.push_back({nr, nc});
        }
    }
    int count = 0;
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c)
            if (g[r][c] == '.' && !open[r][c]) ++count;
    return count;
}
// [endregion]

int main() {
    int h, w;
    std::cin >> h >> w;
    std::vector<std::string> g(h);
    for (auto& line : g) std::cin >> line;
    std::cout << enclosedCells(g) << "\n";
}
