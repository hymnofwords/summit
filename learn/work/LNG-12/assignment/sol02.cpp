#include <iostream>
#include <string>
#include <vector>
using namespace std;

// 02: Rotate an H x W grid 90 degrees clockwise (output W x H).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<string> g(H);
    for (int r = 0; r < H; ++r) cin >> g[r];
    vector<string> rot(W, string(H, '.'));
    for (int r = 0; r < H; ++r)
        for (int c = 0; c < W; ++c)
            rot[c][H - 1 - r] = g[r][c];
    cout << W << ' ' << H << '\n';
    for (const string& row : rot) cout << row << '\n';
    return 0;
}
