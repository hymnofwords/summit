// Parents from an edge list, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i + 1 < n; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    // [region snippet]
    vector<int> parent(n + 1, 0), stack = {1};
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        for (int w : adj[v])
            if (w != parent[v]) { parent[w] = v; stack.push_back(w); }
    }
    // [endregion]
    for (int v = 2; v <= n; ++v) printf(v > 2 ? " %d" : "%d", parent[v]);
    puts("");
}
