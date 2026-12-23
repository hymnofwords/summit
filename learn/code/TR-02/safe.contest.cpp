// Safe towns, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    // [region snippet]
    auto bfs = [&](int s) {
        vector<int> d(n + 1, -1), q = {s};
        d[s] = 0;
        for (size_t i = 0; i < q.size(); ++i)
            for (int v : g[q[i]])
                if (d[v] < 0) d[v] = d[q[i]] + 1, q.push_back(v);
        return d;
    };
    auto far = [&](const vector<int>& d) { return int(max_element(d.begin() + 1, d.end()) - d.begin()); };
    vector<int> da = bfs(far(bfs(1)));
    vector<int> db = bfs(far(da));
    int ans = 0;
    for (int v = 1; v <= n; ++v) ans += max(da[v], db[v]) <= k;
    // [endregion]
    printf("%d\n", ans);
}
