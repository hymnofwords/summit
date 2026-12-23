#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    scanf("%d", &n);
    vector<int> parent(n + 1, 0), depth(n + 1, 0);
    for (int v = 2; v <= n; ++v) scanf("%d", &parent[v]);
    for (int v = 1; v <= n; ++v) { int x = v, d = 0; while (parent[x]) { x = parent[x]; ++d; } depth[v] = d; }
    scanf("%d", &q);
    while (q--) {
        int u, v;
        scanf("%d %d", &u, &v);
        while (depth[u] > depth[v]) u = parent[u];
        while (depth[v] > depth[u]) v = parent[v];
        while (u != v) { u = parent[u]; v = parent[v]; }
        printf("%d\n", u);
    }
}
