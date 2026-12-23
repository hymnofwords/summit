// How many cheapest networks? Contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<array<int, 3>> e(m);
    for (auto& [w, a, b] : e) scanf("%d %d %d", &a, &b, &w);
    // [region snippet]
    const long long MOD = 998244353;
    sort(e.begin(), e.end());
    vector<int> p(n + 1);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    long long ans = 1;
    for (int i = 0, j; i < m; i = j) {
        for (j = i; j < m && e[j][0] == e[i][0]; ++j) {}
        vector<pair<int, int>> c;
        for (int k = i; k < j; ++k) {
            int x = find(e[k][1]), y = find(e[k][2]);
            if (x != y) c.push_back({x, y});
        }
        int need = 0;
        for (int k = i; k < j; ++k) {
            int x = find(e[k][1]), y = find(e[k][2]);
            if (x != y) p[x] = y, ++need;
        }
        int ways = 0, K = c.size();
        for (int mask = 0; mask < (1 << K); ++mask) {
            if (__builtin_popcount(mask) != need) continue;
            map<int, int> q;
            function<int(int)> f = [&](int x) { return q.count(x) && q[x] != x ? q[x] = f(q[x]) : x; };
            bool ok = true;
            for (int t = 0; t < K && ok; ++t)
                if (mask >> t & 1) {
                    int x = f(c[t].first), y = f(c[t].second);
                    if (x == y) ok = false;
                    else q[x] = y;
                }
            ways += ok;
        }
        ans = ans * ways % MOD;
    }
    // [endregion]
    printf("%lld\n", ans);
}
