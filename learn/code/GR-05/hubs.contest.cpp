// Hubs on a line, contest version.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll, int> P;

int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n);
    for (auto& x : a) scanf("%lld", &x);
    // [region snippet]
    vector<int> p(n), g(n);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    const P NONE = {(ll)4e18, -1};
    ll total = 0;
    for (int groups = n; groups > 1;) {
        for (int i = 0; i < n; ++i) g[i] = find(i);
        vector<array<ll, 3>> best(n, {(ll)4e18, -1, -1}), gb(n, {(ll)4e18, -1, -1});
        for (int side = 0; side < 2; ++side) {              // side 0 looks left, side 1 looks right
            P b1 = NONE, b2 = NONE;
            int g1 = -1;
            for (int t = 0; t < n; ++t) {
                int i = side ? n - 1 - t : t;
                P c = g[i] == g1 ? b2 : b1;
                if (c.second >= 0) {
                    array<ll, 3> e = side ? array<ll, 3>{c.first + a[i] - i, i, c.second} : array<ll, 3>{c.first + a[i] + i, c.second, i};
                    best[i] = min(best[i], e);
                }
                P item = {side ? a[i] + i : a[i] - i, i};
                if (g[i] == g1) b1 = min(b1, item);
                else if (item < b1) b2 = b1, b1 = item, g1 = g[i];
                else b2 = min(b2, item);
            }
        }
        for (int i = 0; i < n; ++i) gb[g[i]] = min(gb[g[i]], best[i]);
        for (int v = 0; v < n; ++v)
            if (gb[v][1] >= 0) {
                int x = find(gb[v][1]), y = find(gb[v][2]);
                if (x != y) p[x] = y, total += gb[v][0], --groups;
            }
    }
    // [endregion]
    printf("%lld\n", total);
}
