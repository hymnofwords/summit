#include <bits/stdc++.h>
using namespace std;
int main() {
    int h, w, n;
    cin >> h >> w >> n;
    set<pair<int, int>> b;
    while (n--) { int r, c; cin >> r >> c; b.insert({r, c}); }
    vector<vector<long long>> d(h + 1, vector<long long>(w + 1, 0));
    for (int r = 1; r <= h; ++r)
        for (int c = 1; c <= w; ++c) {
            if (b.count({r, c})) continue;
            d[r][c] = (r == 1 && c == 1) ? 1 : (d[r - 1][c] + d[r][c - 1]) % 1000000007;
        }
    cout << d[h][w] << "\n";
}
