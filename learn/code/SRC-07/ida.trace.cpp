#include <bits/stdc++.h>
using namespace std;
// Iterative deepening on one eight puzzle board: for each limit, how many boards are looked at.
int board[9], limitMoves; long long nodes;
int md(int t, int p) { return abs(p / 3 - (t - 1) / 3) + abs(p % 3 - (t - 1) % 3); }
int dfs(int moves, int est, int blank, int prev) {
    ++nodes;
    if (moves + est > limitMoves) return moves + est;
    if (est == 0) return -1;
    static const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    int over = INT_MAX;
    for (int d = 0; d < 4; ++d) {
        int r = blank / 3 + dr[d], c = blank % 3 + dc[d];
        if (r < 0 || r > 2 || c < 0 || c > 2) continue;
        int to = r * 3 + c; if (to == prev) continue;
        int t = board[to]; board[blank] = t; board[to] = 0;
        int res = dfs(moves + 1, est + md(t, blank) - md(t, to), to, blank);
        board[to] = t; board[blank] = 0;
        if (res == -1) return -1;
        over = min(over, res);
    }
    return over;
}
int main() {
    int init[9] = {8, 1, 3, 4, 0, 2, 7, 6, 5};
    copy(init, init + 9, board);
    int blank = 0, est = 0;
    for (int i = 0; i < 9; ++i) { if (!board[i]) blank = i; else est += md(board[i], i); }
    printf("start 8 1 3 / 4 0 2 / 7 6 5, Manhattan estimate %d\n\n| round | limit | boards looked at | result |\n|---:|---:|---:|---|\n", est);
    int round = 0;
    for (limitMoves = est;;) {
        nodes = 0;
        int r = dfs(0, est, blank, -1);
        ++round;
        if (r == -1) { printf("| %d | %d | %lld | goal found: the answer is %d moves |\n", round, limitMoves, nodes, limitMoves); break; }
        printf("| %d | %d | %lld | no goal within %d moves; the cheapest cut was %d |\n", round, limitMoves, nodes, limitMoves, r);
        limitMoves = r;
    }
}
