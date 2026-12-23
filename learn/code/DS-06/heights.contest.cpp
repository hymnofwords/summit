// Known height gaps, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    // [region snippet]
    vector<int> p(n + 1), sz(n + 1, 1);
    vector<long long> w(n + 1, 0);                          // w[x] = height(x) - height(p[x]); relative to the root after find
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) {
        if (p[x] == x) return x;
        int r = find(p[x]);
        w[x] += w[p[x]];
        return p[x] = r;
    };
    // [endregion]
    while (q--) {
        int t, a, b;
        scanf("%d %d %d", &t, &a, &b);
        int ra = find(a), rb = find(b);
        if (t == 1) {
            long long d;
            scanf("%lld", &d);
            if (ra == rb) { puts(w[b] - w[a] == d ? "YES" : "NO"); continue; }
            long long gap = d + w[a] - w[b];
            if (sz[ra] < sz[rb]) p[ra] = rb, w[ra] = -gap, sz[rb] += sz[ra];
            else p[rb] = ra, w[rb] = gap, sz[ra] += sz[rb];
            puts("YES");
        } else if (ra == rb) printf("%lld\n", w[b] - w[a]);
        else puts("?");
    }
}
