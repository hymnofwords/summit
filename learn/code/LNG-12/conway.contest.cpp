#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<string> cur(H + 2, string(W + 2, '.'));
    for (int r = 1; r <= H; ++r) {
        string s;
        cin >> s;
        for (int c = 1; c <= W; ++c) cur[r][c] = s[c - 1];
    }
    vector<string> nxt = cur;
    for (int r = 1; r <= H; ++r) {
        for (int c = 1; c <= W; ++c) {
            int live = 0;
            for (int dr = -1; dr <= 1; ++dr)
                for (int dc = -1; dc <= 1; ++dc)
                    if ((dr || dc) && cur[r + dr][c + dc] == '#') ++live;
            nxt[r][c] = (live == 3 || (live == 2 && cur[r][c] == '#')) ? '#' : '.';
        }
    }
    for (int r = 1; r <= H; ++r) {
        for (int c = 1; c <= W; ++c) cout << nxt[r][c];
        cout << '\n';
    }
    return 0;
}
