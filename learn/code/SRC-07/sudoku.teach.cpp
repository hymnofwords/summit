// Sudoku with a solution counter, teaching version.
// Input: nine lines of nine characters, digits 1-9 or '.' for an empty cell.
// Output: the number of ways to complete the grid, but at most 2 (so 0, 1 or 2 means: none, exactly one, more than one).
#include <iostream>
#include <string>

// [region solve]
int grid[9][9];
int rowUsed[9], colUsed[9], boxUsed[9];           // bit d set = digit d is already in that row / column / box
int found;

int box(int r, int c) { return r / 3 * 3 + c / 3; }

bool place(int r, int c, int d) {                  // used for the given digits: false if the grid breaks a rule
    int bit = 1 << d;
    if ((rowUsed[r] | colUsed[c] | boxUsed[box(r, c)]) & bit) return false;
    rowUsed[r] |= bit; colUsed[c] |= bit; boxUsed[box(r, c)] |= bit;
    grid[r][c] = d;
    return true;
}

void solve() {
    if (found >= 2) return;                        // two solutions are enough to answer
    // Most constrained cell first: the empty cell with the fewest digits that could go there.
    int bestR = -1, bestC = -1, bestMask = 0, bestCount = 10;
    for (int r = 0; r < 9; ++r)
        for (int c = 0; c < 9; ++c) {
            if (grid[r][c]) continue;
            int free = ~(rowUsed[r] | colUsed[c] | boxUsed[box(r, c)]) & 0x3FE;   // bits 1..9 that are still free
            int cnt = __builtin_popcount(free);
            if (cnt < bestCount) { bestCount = cnt; bestR = r; bestC = c; bestMask = free; }
        }
    if (bestR < 0) { ++found; return; }            // no empty cell left: a full solution
    for (int free = bestMask; free; free &= free - 1) {     // bestCount can be 0: then the loop is empty and the branch dies
        int d = __builtin_ctz(free), bit = 1 << d;
        rowUsed[bestR] |= bit; colUsed[bestC] |= bit; boxUsed[box(bestR, bestC)] |= bit;
        grid[bestR][bestC] = d;
        solve();
        grid[bestR][bestC] = 0;
        rowUsed[bestR] ^= bit; colUsed[bestC] ^= bit; boxUsed[box(bestR, bestC)] ^= bit;
    }
}
// [endregion]

int main() {
    bool legal = true;
    for (int r = 0; r < 9; ++r) {
        std::string line;
        std::cin >> line;
        for (int c = 0; c < 9; ++c)
            if (line[c] != '.' && !place(r, c, line[c] - '0')) legal = false;
    }
    if (legal) solve();
    std::cout << found << "\n";
}
