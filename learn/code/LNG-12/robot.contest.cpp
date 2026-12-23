#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W, r, c;
    if (!(cin >> H >> W >> r >> c)) return 0;
    vector<string> g(H);
    for (int i = 0; i < H; ++i) cin >> g[i];
    string cmds;
    cin >> cmds;
    const int dr[4] = {-1, 0, 1, 0};
    const int dc[4] = { 0, 1, 0,-1};
    int d = 0;
    for (char ch : cmds) {
        if (ch == 'R') d = (d + 1) & 3;
        else if (ch == 'L') d = (d + 3) & 3;
        else {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < H && nc >= 0 && nc < W && g[nr][nc] == '.') {
                r = nr;
                c = nc;
            }
        }
    }
    cout << r << ' ' << c << ' ' << "URDL"[d] << '\n';
    return 0;
}
