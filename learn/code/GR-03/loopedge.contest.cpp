// The cable that closes a loop, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        // [region snippet]
        vector<int> par(n + 1, 0), q = {a};
        par[a] = a;
        for (size_t h = 0; h < q.size(); ++h)
            for (int w : adj[q[h]])
                if (!par[w]) par[w] = q[h], q.push_back(w);
        if (par[b]) {
            vector<int> path;
            for (int v = b; v != a; v = par[v]) path.push_back(v);
            path.push_back(a);
            reverse(path.begin(), path.end());
            printf("%d\n", (int)path.size());
            for (size_t j = 0; j < path.size(); ++j) printf("%d%c", path[j], j + 1 < path.size() ? ' ' : '\n');
            return 0;
        }
        // [endregion]
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    puts("-1");
}
