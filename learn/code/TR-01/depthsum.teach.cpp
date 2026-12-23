// Height and total subtree size, teaching version.
// Input: n, then the n - 1 edges of a tree rooted at node 1.
// Output: the height (the largest depth, the root has depth 0) and the sum of all subtree sizes.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
struct Totals { int height; long long sizeSum; };

Totals totals(int n, const vector<vector<int>>& adj) {
    vector<int> parent(n + 1, 0), depth(n + 1, 0), order;
    vector<int> stack = {1};
    while (!stack.empty()) {                               // preorder: a parent always appears before its children
        int v = stack.back();
        stack.pop_back();
        order.push_back(v);
        for (int w : adj[v])
            if (w != parent[v]) { parent[w] = v; depth[w] = depth[v] + 1; stack.push_back(w); }
    }
    vector<long long> size(n + 1, 1);
    for (int i = n - 1; i > 0; --i) size[parent[order[i]]] += size[order[i]];   // children are finished before their parent
    Totals t{0, 0};
    for (int v = 1; v <= n; ++v) { t.height = max(t.height, depth[v]); t.sizeSum += size[v]; }
    return t;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i + 1 < n; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    Totals t = totals(n, adj);
    cout << t.height << " " << t.sizeSum << "\n";
}
