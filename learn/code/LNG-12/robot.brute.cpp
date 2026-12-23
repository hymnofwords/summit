#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Deliberately verbose explicit switch brute force to cross-check dr/dc.
int main() {
    int H, W, r, c;
    if (!(cin >> H >> W >> r >> c)) return 0;
    vector<string> g(H);
    for (int i = 0; i < H; ++i) cin >> g[i];
    string cmds;
    cin >> cmds;
    char dir = 'U';
    for (char ch : cmds) {
        if (ch == 'R') {
            if (dir == 'U') dir = 'R';
            else if (dir == 'R') dir = 'D';
            else if (dir == 'D') dir = 'L';
            else dir = 'U';
        } else if (ch == 'L') {
            if (dir == 'U') dir = 'L';
            else if (dir == 'L') dir = 'D';
            else if (dir == 'D') dir = 'R';
            else dir = 'U';
        } else if (ch == 'F') {
            int nr = r, nc = c;
            if (dir == 'U') --nr;
            else if (dir == 'R') ++nc;
            else if (dir == 'D') ++nr;
            else --nc;
            if (nr >= 0 && nr < H && nc >= 0 && nc < W && g[nr][nc] != '#') {
                r = nr;
                c = nc;
            }
        }
    }
    cout << r << ' ' << c << ' ' << dir << '\n';
    return 0;
}
