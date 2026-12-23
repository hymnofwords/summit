// Eight puzzle, contest version: the same search with the distances in a table.
#include <bits/stdc++.h>
using namespace std;

int board[9], limitMoves, md[9][9];

// [region snippet]
int dfs(int moves, int est, int blank, int prev) {
    if (moves + est > limitMoves) return moves + est;
    if (est == 0) return -1;
    static const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    int over = INT_MAX;
    for (int d = 0; d < 4; ++d) {
        int r = blank / 3 + dr[d], c = blank % 3 + dc[d];
        if (r < 0 || r > 2 || c < 0 || c > 2) continue;
        int to = r * 3 + c;
        if (to == prev) continue;
        int t = board[to];
        board[blank] = t; board[to] = 0;
        int res = dfs(moves + 1, est + md[t][blank] - md[t][to], to, blank);
        board[to] = t; board[blank] = 0;
        if (res == -1) return -1;
        over = min(over, res);
    }
    return over;
}
// [endregion]

int main() {
    for (int& x : board) scanf("%d", &x);
    for (int t = 1; t <= 8; ++t)
        for (int p = 0; p < 9; ++p) md[t][p] = abs(p / 3 - (t - 1) / 3) + abs(p % 3 - (t - 1) % 3);
    int inv = 0;
    for (int i = 0; i < 9; ++i) for (int j = i + 1; j < 9; ++j) inv += board[i] && board[j] && board[i] > board[j];
    if (inv & 1) { puts("-1"); return 0; }
    int blank = 0, est = 0;
    for (int i = 0; i < 9; ++i) { if (!board[i]) blank = i; else est += md[board[i]][i]; }
    for (limitMoves = est;;) {
        int r = dfs(0, est, blank, -1);
        if (r == -1) { printf("%d\n", limitMoves); return 0; }
        limitMoves = r;
    }
}
