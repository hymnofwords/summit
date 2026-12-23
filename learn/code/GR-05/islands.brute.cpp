// Brute force: try every subset of ferry links; keep the cheapest one that joins everything.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<pair<int, int>> fr(k);
    for (auto& [a, b] : fr) cin >> a >> b;
    vector<array<int, 3>> f(m);
    for (auto& [a, b, w] : f) cin >> a >> b >> w;
    long long best = -1;
    int bestCount = 0;
    for (int mask = 0; mask < (1 << m); ++mask) {
        vector<int> p(n + 1);
        iota(p.begin(), p.end(), 0);
        function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
        for (auto [a, b] : fr) p[find(a)] = find(b);
        long long cost = 0;
        int cnt = 0;
        for (int i = 0; i < m; ++i)
            if (mask >> i & 1) p[find(f[i][0])] = find(f[i][1]), cost += f[i][2], ++cnt;
        bool ok = true;
        for (int v = 1; v <= n; ++v) ok = ok && find(v) == find(1);
        if (ok && (best < 0 || cost < best)) best = cost, bestCount = cnt;
    }
    if (best < 0) puts("-1");
    else printf("%d %lld\n", bestCount, best);
}
