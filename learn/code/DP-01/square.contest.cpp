// Largest free square, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int h, w;
    scanf("%d %d", &h, &w);
    vector<string> g(h);
    static char buffer[2048];
    for (auto& row : g) { scanf("%s", buffer); row = buffer; }
    // [region snippet]
    vector<vector<int>> side(h, vector<int>(w, 0));
    int best = 0;
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c) {
            if (g[r][c] == '#') continue;
            side[r][c] = (r == 0 || c == 0) ? 1 : 1 + min({side[r - 1][c], side[r][c - 1], side[r - 1][c - 1]});
            best = max(best, side[r][c]);
        }
    // [endregion]
    printf("%d\n", best);
}
