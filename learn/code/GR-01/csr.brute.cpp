#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) { int u, v; scanf("%d %d", &u, &v); adj[u].push_back(v); }
    for (int v = 1; v <= n; ++v) { printf("%d", (int)adj[v].size()); for (int w : adj[v]) printf(" %d", w); printf("\n"); }
}
