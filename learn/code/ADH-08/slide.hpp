#pragma once
#include <cstdlib>
#include <vector>

// A sliding puzzle with R rows and C columns, both at least 2. The list reads the board
// row by row; 0 is the gap. The goal is 1, 2, ..., R*C-1, 0.
// [region solve]
bool solvable(int R, int C, const std::vector<int>& board) {
    int cells = R * C;
    // Where does the tile in each cell belong? The gap belongs in the last cell.
    std::vector<int> home(cells);
    int gap = 0;
    for (int i = 0; i < cells; ++i) {
        home[i] = board[i] == 0 ? cells - 1 : board[i] - 1;
        if (board[i] == 0) gap = i;
    }
    int circles = 0;
    std::vector<char> seen(cells, 0);
    for (int i = 0; i < cells; ++i) {
        if (seen[i]) continue;
        ++circles;
        for (int j = i; !seen[j]; j = home[j]) seen[j] = 1;
    }
    int swaps = cells - circles;    // parity of the arrangement
    int walk = std::abs(gap / C - (R - 1)) + std::abs(gap % C - (C - 1));
    return swaps % 2 == walk % 2;
}
// [endregion]
