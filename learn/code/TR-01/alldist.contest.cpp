// Sum of all distances, contest version.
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
    vector<int> parent(n + 1, 0), order, stack = {1};
    vector<long long> size(n + 1, 1);
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        order.push_back(v);
        for (int w : adj[v])
            if (w != parent[v]) { parent[w] = v; stack.push_back(w); }
    }
    long long total = 0;
    for (int i = n - 1; i > 0; --i) {
        int v = order[i];
        size[parent[v]] += size[v];
        total += size[v] * (n - size[v]);
    }
    // [endregion]
    printf("%lld\n", total);
}
