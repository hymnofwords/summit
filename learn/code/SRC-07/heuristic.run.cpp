#include <bits/stdc++.h>
using namespace std;
// Iterative deepening on the eight puzzle with three estimates of the moves still needed: none, misplaced tiles, Manhattan distances.
int board[9], limitMoves, mode;
long long nodes;
int md(int t, int p) { return abs(p / 3 - (t - 1) / 3) + abs(p % 3 - (t - 1) % 3); }
int h(int t, int p) { return mode == 0 ? 0 : mode == 1 ? (p != t - 1) : md(t, p); }
int dfs(int moves, int est, int blank, int prev, bool atGoal) {
    ++nodes;
    if (moves + est > limitMoves) return moves + est;
    if (atGoal) return -1;
    static const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    int over = INT_MAX;
    for (int d = 0; d < 4; ++d) {
        int r = blank / 3 + dr[d], c = blank % 3 + dc[d];
        if (r < 0 || r > 2 || c < 0 || c > 2) continue;
        int to = r * 3 + c; if (to == prev) continue;
        int t = board[to]; board[blank] = t; board[to] = 0;
        bool goal = true; for (int i = 0; i < 8; ++i) if (board[i] != i + 1) goal = false;
        int res = dfs(moves + 1, est + h(t, blank) - h(t, to), to, blank, goal);
        board[to] = t; board[blank] = 0;
        if (res == -1) return -1;
        over = min(over, res);
    }
    return over;
}
long long solve(const int* start, int& answer) {
    copy(start, start + 9, board);
    int blank = 0, est = 0;
    for (int i = 0; i < 9; ++i) { if (!board[i]) blank = i; else est += h(board[i], i); }
    nodes = 0;
    for (limitMoves = est;;) {
        int r = dfs(0, est, blank, -1, false);
        if (r == -1) { answer = limitMoves; return nodes; }
        limitMoves = r;
    }
}
int main() {
    mt19937 rng(11);
    printf("| moves in the shortest solution | boards looked at, no estimate | boards looked at, misplaced tiles | boards looked at, Manhattan |\n|---:|---:|---:|---:|\n");
    for (int target : {6, 10, 14, 18, 22}) {
        int b[9]; long long n[3] = {-1, 0, 0}; int ans[3] = {0, 0, 0};
        for (;;) {                                         // random walks away from the goal until one has the wanted optimal length
            int c0[9] = {1, 2, 3, 4, 5, 6, 7, 8, 0}, blank = 8, prev = -1, len = target + 4 + (int)(rng() % 20);
            for (int i = 0; i < len; ++i) {
                vector<int> opts;
                static const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
                for (int d = 0; d < 4; ++d) { int r = blank / 3 + dr[d], c = blank % 3 + dc[d]; if (r >= 0 && r < 3 && c >= 0 && c < 3 && r * 3 + c != prev) opts.push_back(r * 3 + c); }
                int to = opts[rng() % opts.size()]; swap(c0[blank], c0[to]); prev = blank; blank = to;
            }
            copy(c0, c0 + 9, b);
            mode = 2; solve(b, ans[2]);
            if (ans[2] == target) break;
        }
        mode = 2; n[2] = solve(b, ans[2]);
        mode = 1; n[1] = solve(b, ans[1]);
        if (target <= 14) { mode = 0; n[0] = solve(b, ans[0]); }
        printf("| %d | %s | %lld | %lld |\n", target, n[0] < 0 ? "not run: far too many" : to_string(n[0]).c_str(), n[1], n[2]);
        if (ans[1] != ans[2]) printf("MISMATCH\n");
    }
}
