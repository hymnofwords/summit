// Black nodes below a node, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d", &n);
    vector<int> colour(n + 1, 0);
    for (int v = 1; v <= n; ++v) scanf("%d", &colour[v]);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i + 1 < n; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    // [region snippet]
    vector<int> parent(n + 1, 0), order, count(colour), stack = {1};
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        order.push_back(v);
        for (int w : adj[v])
            if (w != parent[v]) { parent[w] = v; stack.push_back(w); }
    }
    for (int i = n - 1; i > 0; --i) count[parent[order[i]]] += count[order[i]];
    // [endregion]
    scanf("%d", &q);
    while (q--) {
        int v;
        scanf("%d", &v);
        printf("%d\n", count[v]);
    }
}
