#include <array>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// One step of Conway's Game of Life using a separate nxt buffer.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<string> cur(H);
    for (int r = 0; r < H; ++r) cin >> cur[r];

    constexpr array<int, 8> dr = {-1,-1, 0, 1, 1, 1, 0,-1};
    constexpr array<int, 8> dc = { 0, 1, 1, 1, 0,-1,-1,-1};

    vector<string> nxt(H, string(W, '.'));
    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            int live = 0;
            for (int d = 0; d < 8; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (0 <= nr && nr < H && 0 <= nc && nc < W && cur[nr][nc] == '#')
                    ++live;
            }
            if (cur[r][c] == '#')
                nxt[r][c] = (live == 2 || live == 3) ? '#' : '.';
            else
                nxt[r][c] = (live == 3) ? '#' : '.';
        }
    }
    cur.swap(nxt);
    for (const string& row : cur) cout << row << '\n';
    return 0;
}
