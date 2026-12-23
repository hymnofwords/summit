// Is the cable network a forest, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<pair<int, int>>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back({b, i});
        adj[b].push_back({a, i});
    }
    // [region snippet]
    vector<char> seen(n + 1, 0);
    bool found = false;
    function<bool(int, int)> dfs = [&](int v, int fromCable) {
        seen[v] = 1;
        for (auto [u, id] : adj[v]) {
            if (id == fromCable) continue;
            if (seen[u] || dfs(u, id)) return true;
        }
        return false;
    };
    for (int v = 1; v <= n && !found; ++v)
        if (!seen[v]) found = dfs(v, -1);
    // [endregion]
    puts(found ? "YES" : "NO");
}
