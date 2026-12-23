#include <array>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    vector<string> g = {
        ".#..",
        "..#.",
        "...."
    };
    int H = (int)g.size(), W = (int)g[0].size();
    int r = 2, c = 0, d = 1;  // starts facing R
    string cmds = "FLFRFLF";
    constexpr array<int, 4> dr = {-1, 0, 1, 0};
    constexpr array<int, 4> dc = { 0, 1, 0,-1};
    const char name[] = "URDL";

    cout << "| Step | Cmd | Action | r | c | dir |\n";
    cout << "|---:|:---:|---|---:|---:|:---:|\n";
    cout << "| 0 | - | start | " << r << " | " << c << " | " << name[d] << " |\n";
    for (size_t i = 0; i < cmds.size(); ++i) {
        char ch = cmds[i];
        string action;
        if (ch == 'R') { d = (d + 1) % 4; action = "turn right"; }
        else if (ch == 'L') { d = (d + 3) % 4; action = "turn left"; }
        else {
            int nr = r + dr[d], nc = c + dc[d];
            if (0 <= nr && nr < H && 0 <= nc && nc < W && g[nr][nc] != '#') {
                r = nr; c = nc;
                action = "step ok";
            } else {
                action = "blocked";
            }
        }
        cout << "| " << (i + 1) << " | `" << ch << "` | " << action
             << " | " << r << " | " << c << " | " << name[d] << " |\n";
    }
    return 0;
}
