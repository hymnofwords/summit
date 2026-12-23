// Eight puzzle, teaching version.
// Input: three lines of three integers, the tiles 1..8 and 0 for the blank. A move slides a tile next to the blank into the blank.
// Output: the least number of moves that produces the board 1 2 3 / 4 5 6 / 7 8 0, or -1 if that is impossible.
#include <cstdlib>
#include <iostream>

// [region solve]
int board[9];                                  // board[i] = tile at cell i (row-major), 0 = blank
int limit;                                     // the search tries to finish within "limit" moves

// Manhattan distance of tile t standing on cell p from its goal cell t - 1 (tile t belongs at index t - 1).
int away(int t, int p) { return std::abs(p / 3 - (t - 1) / 3) + std::abs(p % 3 - (t - 1) % 3); }

// Returns -1 when the goal is reached, otherwise the smallest total (moves so far + estimate) that went over the limit.
int search(int moves, int estimate, int blank, int previous) {
    if (moves + estimate > limit) return moves + estimate;
    if (estimate == 0) return -1;                         // every tile is home: the blank is home as well
    int smallestOver = 1 << 30;
    const int DELTA[4] = {-3, 3, -1, 1};
    for (int d = 0; d < 4; ++d) {
        int to = blank + DELTA[d];
        if (to < 0 || to > 8) continue;
        if (DELTA[d] == -1 && blank % 3 == 0) continue;     // would leave the board on the left
        if (DELTA[d] == 1 && blank % 3 == 2) continue;      // ... on the right
        if (to == previous) continue;                       // never undo the last move
        int tile = board[to];
        int change = away(tile, blank) - away(tile, to);    // the tile moves from "to" into the blank cell
        board[blank] = tile; board[to] = 0;
        int r = search(moves + 1, estimate + change, to, blank);
        board[to] = tile; board[blank] = 0;
        if (r == -1) return -1;
        if (r < smallestOver) smallestOver = r;
    }
    return smallestOver;
}

int solve() {
    int inversions = 0;
    for (int i = 0; i < 9; ++i)
        for (int j = i + 1; j < 9; ++j) inversions += board[i] && board[j] && board[i] > board[j];
    if (inversions % 2) return -1;                          // half of the boards can never be solved
    int blank = 0, estimate = 0;
    for (int i = 0; i < 9; ++i) { if (!board[i]) blank = i; else estimate += away(board[i], i); }
    // Iterative deepening: try limit = estimate, then the next total that was cut off, and so on.
    for (limit = estimate;;) {
        int r = search(0, estimate, blank, -1);
        if (r == -1) return limit;
        limit = r;
    }
}
// [endregion]

int main() {
    for (int& x : board) std::cin >> x;
    std::cout << solve() << "\n";
}
