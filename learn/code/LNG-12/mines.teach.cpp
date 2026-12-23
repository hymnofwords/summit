#include <array>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<string> g(H);
    for (int r = 0; r < H; ++r) cin >> g[r];

    constexpr array<int, 8> dr = {-1,-1, 0, 1, 1, 1, 0,-1};
    constexpr array<int, 8> dc = { 0, 1, 1, 1, 0,-1,-1,-1};

    auto inBounds = [&](int r, int c) {
        return 0 <= r && r < H && 0 <= c && c < W;
    };

    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            if (g[r][c] == '#') {
                cout << '#';
                continue;
            }
            int cnt = 0;
            for (int d = 0; d < 8; ++d) {
                int nr = r + dr[d];
                int nc = c + dc[d];
                if (inBounds(nr, nc) && g[nr][nc] == '#') ++cnt;
            }
            cout << cnt;
        }
        cout << '\n';
    }
    return 0;
}
