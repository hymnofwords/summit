#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region setup]
struct LongPath {
    int n;
    vector<vector<int>> adj;
    vector<int> parent, order, height, deep, pos;     // deep = child with the tallest subtree
    vector<ll> level;                                 // one shared shelf: level[pos[v] + d]
    explicit LongPath(vector<vector<int>> g)
        : n((int)g.size()), adj(std::move(g)), parent(n, -1), height(n, 1), deep(n, -1), pos(n, 0), level(n, 0) {
        order.push_back(0);
        for (int i = 0; i < (int)order.size(); ++i)   // order grows while we walk through it
            for (int c : adj[order[i]]) if (c != parent[order[i]]) parent[c] = order[i], order.push_back(c);
        for (int i = n - 1; i > 0; --i) {
            int v = order[i], p = parent[v];
            if (height[v] + 1 > height[p]) height[p] = height[v] + 1, deep[p] = v;
        }
        int free = height[0];                         // the root's path takes the first height[0] places
        for (int v : order)
            for (int c : adj[v]) if (c != parent[v]) {
                if (c == deep[v]) pos[c] = pos[v] + 1;   // inherit the shelf, moved by one level
                else pos[c] = free, free += height[c];
            }
    }
    // [endregion]
    // [region merge]
    // for every v: the depth below v with the most vertices (smallest depth on a tie),
    // and the number of pairs of vertices exactly k apart
    pair<vector<int>, ll> run(int k) {
        vector<int> widest(n);
        ll pairs = 0;
        for (int i = n - 1; i >= 0; --i) {
            int v = order[i];
            ll* mine = level.data() + pos[v];
            mine[0] = 1;                              // v itself; deeper levels came from deep[v]
            widest[v] = deep[v] < 0 ? 0 : widest[deep[v]] + 1;
            if (mine[widest[v]] == 1) widest[v] = 0;
            if (k < height[v]) pairs += mine[k];      // v with the vertices k below it on the deep side
            for (int c : adj[v]) if (c != parent[v] && c != deep[v]) {
                ll* theirs = level.data() + pos[c];
                for (int d = 0; d < height[c]; ++d) { // count first ...
                    int rest = k - 1 - d;
                    if (rest >= 0 && rest < height[v]) pairs += theirs[d] * mine[rest];
                }
                for (int d = 0; d < height[c]; ++d) { // ... then pour
                    mine[d + 1] += theirs[d];
                    if (mine[d + 1] > mine[widest[v]] || (mine[d + 1] == mine[widest[v]] && d + 1 < widest[v]))
                        widest[v] = d + 1;
                }
            }
        }
        return {widest, pairs};
    }
    // [endregion]
};
int main() {
    int n, k;
    cin >> n >> k;
    vector<vector<int>> g(n);
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b), g[b].push_back(a);
    }
    LongPath t(g);
    auto [widest, pairs] = t.run(k);
    for (int w : widest) cout << w << " ";
    cout << "\n" << pairs << "\n";
}
