// Largest lake, teaching version: a recursive flood fill on a grid.
// Input: h w, then h rows of w characters: '.' is water, '#' is rock.
// Output: the number of cells of the largest lake (water cells joined by moves up, down, left, right); 0 if there is no water.
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
// [region solve]
const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};
std::vector<std::string> grid;
int rows, cols;

int fill(int r, int c) {                           // turns the lake that contains (r, c) into rock and returns its size
    grid[r][c] = '#';                              // using the grid itself as the "seen" table
    int size = 1;
    for (int d = 0; d < 4; ++d) {
        int nr = r + DR[d], nc = c + DC[d];
        if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || grid[nr][nc] != '.') continue;
        size += fill(nr, nc);
    }
    return size;
}
// [endregion]

int main() {
    std::cin >> rows >> cols;
    grid.resize(rows);
    for (auto& line : grid) std::cin >> line;
    int biggest = 0;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            if (grid[r][c] == '.') biggest = std::max(biggest, fill(r, c));
    std::cout << biggest << "\n";
}
