#include <bits/stdc++.h>
using namespace std;
int h, w;
vector<vector<long long>> a;
long long go(int r, int c) {                                // every route is followed to the end
    if (r == h - 1 && c == w - 1) return a[r][c];
    long long best = LLONG_MIN;
    if (r + 1 < h) best = max(best, go(r + 1, c));
    if (c + 1 < w) best = max(best, go(r, c + 1));
    return a[r][c] + best;
}
int main() {
    scanf("%d %d", &h, &w);
    a.assign(h, vector<long long>(w));
    for (auto& row : a) for (auto& x : row) scanf("%lld", &x);
    printf("%lld\n", go(0, 0));
}
