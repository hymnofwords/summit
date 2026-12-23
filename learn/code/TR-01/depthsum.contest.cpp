// Height and total subtree size, contest version.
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
    vector<int> parent(n + 1, 0), depth(n + 1, 0), order, stack = {1};
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        order.push_back(v);
        for (int w : adj[v])
            if (w != parent[v]) { parent[w] = v; depth[w] = depth[v] + 1; stack.push_back(w); }
    }
    vector<long long> size(n + 1, 1);
    for (int i = n - 1; i > 0; --i) size[parent[order[i]]] += size[order[i]];
    // [endregion]
    int height = *max_element(depth.begin() + 1, depth.end());
    long long sum = 0;
    for (int v = 1; v <= n; ++v) sum += size[v];
    printf("%d %lld\n", height, sum);
}
