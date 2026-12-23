// Black nodes below a node, teaching version.
// Input: n, colours c_1 .. c_n (1 = black), the n - 1 edges, q, then q nodes v. The root is node 1.
// Output: for each v, the number of black nodes in the subtree of v (v itself included).
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
vector<int> blackBelow(int n, const vector<int>& colour, const vector<vector<int>>& adj) {
    vector<int> parent(n + 1, 0), order;
    vector<int> stack = {1};
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        order.push_back(v);
        for (int w : adj[v])
            if (w != parent[v]) { parent[w] = v; stack.push_back(w); }
    }
    vector<int> count(colour);                             // start with the node itself
    for (int i = n - 1; i > 0; --i) count[parent[order[i]]] += count[order[i]];
    return count;
}
// [endregion]

int main() {
    int n, q;
    cin >> n;
    vector<int> colour(n + 1, 0);
    for (int v = 1; v <= n; ++v) cin >> colour[v];
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i + 1 < n; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> count = blackBelow(n, colour, adj);
    cin >> q;
    while (q--) {
        int v;
        cin >> v;
        cout << count[v] << "\n";
    }
}
