// One cancellation, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<int>> g(n + 1);
    vector<int> deg(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
        ++deg[b];
    }
    // [region snippet]
    auto acyclic = [&](vector<int> d) {
        vector<int> q;
        for (int v = 1; v <= n; ++v)
            if (!d[v]) q.push_back(v);
        for (size_t i = 0; i < q.size(); ++i)
            for (int v : g[q[i]])
                if (--d[v] == 0) q.push_back(v);
        return (int)q.size() == n;
    };
    bool ok = acyclic(deg);
    for (int v = 1; v <= n && !ok; ++v)
        if (deg[v]) {
            --deg[v];
            ok = acyclic(deg);
            ++deg[v];
        }
    // [endregion]
    puts(ok ? "YES" : "NO");
}
