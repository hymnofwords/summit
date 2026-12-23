// Path between two nodes of a tree, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    // [region snippet]
    vector<int> parent(n + 1, 0), depth(n + 1, 0), queue = {1};
    parent[1] = 1;
    for (size_t head = 0; head < queue.size(); ++head)
        for (int w : adj[queue[head]])
            if (!parent[w]) { parent[w] = queue[head]; depth[w] = depth[queue[head]] + 1; queue.push_back(w); }
    auto path = [&](int u, int v) {
        vector<int> left, right;
        while (u != v) {
            if (depth[u] >= depth[v]) { left.push_back(u); u = parent[u]; }
            else { right.push_back(v); v = parent[v]; }
        }
        left.push_back(u);
        reverse(right.begin(), right.end());
        left.insert(left.end(), right.begin(), right.end());
        return left;
    };
    // [endregion]
    while (q--) {
        int u, v;
        scanf("%d %d", &u, &v);
        vector<int> p = path(u, v);
        for (size_t i = 0; i < p.size(); ++i) printf("%d%c", p[i], i + 1 < p.size() ? ' ' : '\n');
    }
}
