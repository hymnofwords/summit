// Joining two networks, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<vector<int>> g(n + 1);
    for (int i = 0; i + 2 < n; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    // [region snippet]
    vector<int> d(n + 1, -1);
    vector<bool> seen(n + 1, false);
    auto bfs = [&](int s) {
        fill(d.begin(), d.end(), -1);
        vector<int> q = {s};
        d[s] = 0;
        for (size_t i = 0; i < q.size(); ++i)
            for (int v : g[q[i]])
                if (d[v] < 0) d[v] = d[q[i]] + 1, q.push_back(v);
        for (int v : q) seen[v] = true;
        return q.back();
    };
    auto diam = [&](int s) { return d[bfs(bfs(s))]; };
    int x = diam(1), r = 1;
    while (seen[r]) ++r;
    int y = diam(r);
    printf("%d\n", max({x, y, (x + 1) / 2 + 1 + (y + 1) / 2}));
    // [endregion]
}
