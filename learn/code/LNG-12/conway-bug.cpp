#include <array>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Deliberate bug: updates g in place while reading neighbours from the same tick.
int main() {
    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<string> g(H);
    for (int r = 0; r < H; ++r) cin >> g[r];
    constexpr array<int, 8> dr = {-1,-1, 0, 1, 1, 1, 0,-1};
    constexpr array<int, 8> dc = { 0, 1, 1, 1, 0,-1,-1,-1};
    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            int live = 0;
            for (int d = 0; d < 8; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (0 <= nr && nr < H && 0 <= nc && nc < W && g[nr][nc] == '#')
                    ++live;
            }
            if (g[r][c] == '#') g[r][c] = (live == 2 || live == 3) ? '#' : '.';
            else g[r][c] = (live == 3) ? '#' : '.';
        }
    }
    for (const string& row : g) cout << row << '\n';
    return 0;
}
