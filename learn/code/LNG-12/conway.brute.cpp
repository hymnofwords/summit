#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<string> cur(H);
    for (int r = 0; r < H; ++r) cin >> cur[r];
    vector<string> nxt(H, string(W, '.'));
    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            int live = 0;
            for (int rr = max(0, r - 1); rr <= min(H - 1, r + 1); ++rr)
                for (int cc = max(0, c - 1); cc <= min(W - 1, c + 1); ++cc)
                    if (!(rr == r && cc == c) && cur[rr][cc] == '#') ++live;
            if (cur[r][c] == '#')
                nxt[r][c] = (live == 2 || live == 3) ? '#' : '.';
            else
                nxt[r][c] = (live == 3) ? '#' : '.';
        }
    }
    for (const string& row : nxt) cout << row << '\n';
    return 0;
}
