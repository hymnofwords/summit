#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<string> g(H);
    for (int r = 0; r < H; ++r) cin >> g[r];
    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            if (g[r][c] == '#') {
                cout << '#';
            } else {
                int cnt = 0;
                for (int rr = max(0, r - 1); rr <= min(H - 1, r + 1); ++rr)
                    for (int cc = max(0, c - 1); cc <= min(W - 1, c + 1); ++cc)
                        if (g[rr][cc] == '#') ++cnt;
                cout << cnt;
            }
        }
        cout << '\n';
    }
    return 0;
}
