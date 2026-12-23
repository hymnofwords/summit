#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// fewest slides that turn a 3 x 3 board into 123/456/780; 0 is the gap; -1 if impossible
struct Puzzle {
    array<int, 9> board{};
    int gap = 0, limit = 0;
    static int distance(int tile, int at) {                  // rows plus columns from home
        return abs((tile - 1) / 3 - at / 3) + abs((tile - 1) % 3 - at % 3);
    }
    bool dfs(int g, int h, int previous) {
        if (g + h > limit) return false;
        if (h == 0) return true;
        const int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        for (int d = 0; d < 4; ++d) {
            int r = gap / 3 + dr[d], c = gap % 3 + dc[d];
            if (r < 0 || r > 2 || c < 0 || c > 2) continue;
            int from = r * 3 + c;
            if (from == previous) continue;                  // never undo the last slide
            int tile = board[from], old = gap;
            int nextH = h - distance(tile, from) + distance(tile, old);
            swap(board[old], board[from]);
            gap = from;
            bool found = dfs(g + 1, nextH, old);
            swap(board[old], board[from]);
            gap = old;
            if (found) return true;
        }
        return false;
    }
    int solve() {
        int inversions = 0, h = 0;
        for (int i = 0; i < 9; ++i) {
            if (board[i] == 0) { gap = i; continue; }
            h += distance(board[i], i);
            for (int j = i + 1; j < 9; ++j)
                inversions += board[j] != 0 && board[j] < board[i];
        }
        if (inversions % 2) return -1;                       // half of all boards cannot be solved
        for (limit = h; !dfs(0, h, -1); limit += 2) {}       // f keeps its parity on this puzzle
        return limit;
    }
};
// [endregion]
int main() {
    Puzzle p;
    for (int& x : p.board) cin >> x;
    cout << p.solve() << "\n";
}
