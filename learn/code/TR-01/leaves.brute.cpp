#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i + 1 < n; ++i) { int a, b; scanf("%d %d", &a, &b); adj[a].push_back(b); adj[b].push_back(a); }
    vector<int> parent(n + 1, -1), children(n + 1, 0);
    vector<int> queue = {1};
    parent[1] = 0;
    for (size_t h = 0; h < queue.size(); ++h)
        for (int w : adj[queue[h]])
            if (parent[w] < 0) { parent[w] = queue[h]; ++children[queue[h]]; queue.push_back(w); }
    int leaves = 0, widest = 0;
    for (int v = 1; v <= n; ++v) { if (children[v] == 0) ++leaves; widest = max(widest, children[v]); }
    printf("%d %d\n", leaves, widest);
}
