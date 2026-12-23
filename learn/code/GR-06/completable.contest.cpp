// Completable tasks, contest version.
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
    vector<int> q;
    for (int v = 1; v <= n; ++v)
        if (!deg[v]) q.push_back(v);
    for (size_t i = 0; i < q.size(); ++i)
        for (int v : g[q[i]])
            if (--deg[v] == 0) q.push_back(v);
    // [endregion]
    printf("%d\n", (int)q.size());
}
