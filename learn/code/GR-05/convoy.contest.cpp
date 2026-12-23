// Convoy, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    vector<array<long long, 3>> e(m);
    for (auto& [w, a, b] : e) scanf("%lld %lld %lld", &a, &b, &w);
    vector<pair<int, int>> q(k);
    for (auto& [x, y] : q) scanf("%d %d", &x, &y);
    // [region snippet]
    sort(e.begin(), e.end());
    auto ok = [&](int cnt) {                                // do the cheapest cnt roads join every pair?
        vector<int> p(n + 1);
        iota(p.begin(), p.end(), 0);
        function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
        for (int i = 0; i < cnt; ++i) p[find(e[i][1])] = find(e[i][2]);
        for (auto [x, y] : q)
            if (find(x) != find(y)) return false;
        return true;
    };
    long long ans;
    if (!ok(m)) ans = -1;
    else if (ok(0)) ans = 0;
    else {
        int lo = 0, hi = m;
        while (hi - lo > 1) {
            int mid = (lo + hi) / 2;
            (ok(mid) ? hi : lo) = mid;
        }
        ans = e[hi - 1][0];
    }
    // [endregion]
    printf("%lld\n", ans);
}
