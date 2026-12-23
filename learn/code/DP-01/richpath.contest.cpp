// Richest route across a grid, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int h, w;
    scanf("%d %d", &h, &w);
    vector<vector<long long>> a(h, vector<long long>(w));
    for (auto& row : a) for (auto& x : row) scanf("%lld", &x);
    // [region snippet]
    const long long NEG = LLONG_MIN / 4;
    vector<vector<long long>> best(h, vector<long long>(w, NEG));
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c) {
            long long before = (r == 0 && c == 0) ? 0 : max(r > 0 ? best[r - 1][c] : NEG, c > 0 ? best[r][c - 1] : NEG);
            best[r][c] = a[r][c] + before;
        }
    // [endregion]
    printf("%lld\n", best[h - 1][w - 1]);
}
