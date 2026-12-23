#include <array>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// 01: Minesweeper neighbour counts (8 directions).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<string> g(H);
    for (int r = 0; r < H; ++r) cin >> g[r];
    constexpr array<int, 8> dr = {-1,-1, 0, 1, 1, 1, 0,-1};
    constexpr array<int, 8> dc = { 0, 1, 1, 1, 0,-1,-1,-1};
    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            if (g[r][c] == '#') {
                cout << '#';
            } else {
                int cnt = 0;
                for (int d = 0; d < 8; ++d) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (0 <= nr && nr < H && 0 <= nc && nc < W && g[nr][nc] == '#')
                        ++cnt;
                }
                cout << cnt;
            }
        }
        cout << '\n';
    }
    return 0;
}
