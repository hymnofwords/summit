#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Equivalent identity: transpose first, then reverse each row.
int main() {
    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<string> g(H);
    for (int r = 0; r < H; ++r) cin >> g[r];
    vector<string> t(W, string(H, '.'));
    for (int r = 0; r < H; ++r)
        for (int c = 0; c < W; ++c)
            t[c][r] = g[r][c];
    for (string& row : t) reverse(row.begin(), row.end());
    cout << W << ' ' << H << '\n';
    for (const string& row : t) cout << row << '\n';
    return 0;
}
