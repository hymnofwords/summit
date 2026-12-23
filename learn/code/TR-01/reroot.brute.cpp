#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, r;
    scanf("%d %d", &n, &r);
    vector<vector<int>> adj(n + 1);
    for (int v = 2; v <= n; ++v) { int p; scanf("%d", &p); adj[p].push_back(v); adj[v].push_back(p); }
    vector<int> parent(n + 1, -1);
    vector<int> queue = {r};
    parent[r] = 0;
    for (size_t h = 0; h < queue.size(); ++h)
        for (int w : adj[queue[h]])
            if (parent[w] < 0) { parent[w] = queue[h]; queue.push_back(w); }
    bool first = true;
    for (int v = 1; v <= n; ++v) {
        if (v == r) continue;
        printf(first ? "%d" : " %d", parent[v]);
        first = false;
    }
    puts("");
}
