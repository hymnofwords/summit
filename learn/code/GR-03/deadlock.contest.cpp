// Deadlock check, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) { int a, b; scanf("%d %d", &a, &b); adj[a].push_back(b); }
    // [region snippet]
    vector<int> state(n + 1, 0);                              // 0 new, 1 on the path, 2 finished
    bool found = false;
    function<void(int)> dfs = [&](int v) {
        state[v] = 1;
        for (int w : adj[v]) {
            if (state[w] == 1) found = true;
            else if (state[w] == 0) dfs(w);
        }
        state[v] = 2;
    };
    for (int v = 1; v <= n; ++v)
        if (!state[v]) dfs(v);
    // [endregion]
    puts(found ? "YES" : "NO");
}
