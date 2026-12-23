// Knights and liars, contest version.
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
    int groups = n;
    bool ok = true;
    for (int i = 0; i < m; ++i) {
        int a, b, t;
        scanf("%d %d %d", &a, &b, &t);
        int ra = find(a), rb = find(b);
        if (ra == rb) { if ((fl[a] ^ fl[b]) != t) ok = false; continue; }
        if (sz[ra] < sz[rb]) swap(ra, rb), swap(a, b);
        p[rb] = ra, fl[rb] = fl[a] ^ fl[b] ^ t, sz[ra] += sz[rb], --groups;
    }
    long long ways = ok;
    for (int i = 0; i < groups && ok; ++i) ways = ways * 2 % 998244353;
    // [endregion]
    printf("%lld\n", ways);
}
