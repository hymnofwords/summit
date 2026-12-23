// First clash, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<pair<int, int>> r(m);
    for (auto& [a, b] : r) scanf("%d %d", &a, &b);
    // [region snippet]
    auto ok = [&](int k) {
        vector<vector<int>> g(n + 1);
        vector<int> d(n + 1), q;
        for (int i = 0; i < k; ++i) g[r[i].first].push_back(r[i].second), ++d[r[i].second];
        for (int v = 1; v <= n; ++v)
            if (!d[v]) q.push_back(v);
        for (size_t i = 0; i < q.size(); ++i)
            for (int v : g[q[i]])
                if (--d[v] == 0) q.push_back(v);
        return (int)q.size() == n;
    };
    int ans = -1;
    if (!ok(m)) {
        int lo = 1, hi = m;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (ok(mid)) lo = mid + 1;
            else hi = mid;
        }
        ans = lo;
    }
    // [endregion]
    printf("%d\n", ans);
}
