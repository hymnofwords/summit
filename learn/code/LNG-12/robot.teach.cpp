#include <array>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W, sr, sc;
    if (!(cin >> H >> W >> sr >> sc)) return 0;
    vector<string> g(H);
    for (int r = 0; r < H; ++r) cin >> g[r];
    string cmds;
    cin >> cmds;

    constexpr array<int, 4> dr = {-1, 0, 1, 0};  // 0=U, 1=R, 2=D, 3=L
    constexpr array<int, 4> dc = { 0, 1, 0,-1};

    int r = sr, c = sc, d = 0;  // starts facing North (U)
    for (char ch : cmds) {
        if (ch == 'R') {
            d = (d + 1) % 4;
        } else if (ch == 'L') {
            d = (d + 3) % 4;
        } else if (ch == 'F') {
            int nr = r + dr[d];
            int nc = c + dc[d];
            if (0 <= nr && nr < H && 0 <= nc && nc < W && g[nr][nc] != '#') {
                r = nr;
                c = nc;
            }
        }
    }
    const char dirName[] = "URDL";
    cout << r << ' ' << c << ' ' << dirName[d] << '\n';
    return 0;
}
