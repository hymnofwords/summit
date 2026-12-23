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
    cout << W << ' ' << H << '\n';
    for (int c = 0; c < W; ++c) {
        for (int r = H - 1; r >= 0; --r) cout << g[r][c];
        cout << '\n';
    }
    return 0;
}
