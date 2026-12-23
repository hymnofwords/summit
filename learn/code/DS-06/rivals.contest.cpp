// First odd rivalry, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    // [region snippet]
    vector<int> p(n + 1), sz(n + 1, 1), fl(n + 1, 0);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) {
        if (p[x] == x) return x;
        int r = find(p[x]);
        fl[x] ^= fl[p[x]];
        return p[x] = r;
    };
    int ans = 0;
    for (int i = 1; i <= m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        int ra = find(a), rb = find(b);
        if (ra == rb) {
            if (fl[a] == fl[b] && !ans) ans = i;
            continue;
        }
        if (sz[ra] < sz[rb]) swap(ra, rb), swap(a, b);
        p[rb] = ra, fl[rb] = fl[a] ^ fl[b] ^ 1, sz[ra] += sz[rb];
    }
    // [endregion]
    printf("%d\n", ans);
}
