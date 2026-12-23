#include <bits/stdc++.h>
using namespace std;
// The same tree held up by node 1 and by node 5: the children of a node are its neighbours except the one above it.
int main() {
    int n = 7;
    vector<pair<int, int>> e = {{1, 2}, {1, 3}, {2, 4}, {2, 5}, {3, 6}, {3, 7}};
    vector<vector<int>> adj(n + 1);
    for (auto [a, b] : e) { adj[a].push_back(b); adj[b].push_back(a); }
    printf("edges: 1-2, 1-3, 2-4, 2-5, 3-6, 3-7\n\n| node | neighbours | children if node 1 is the root | children if node 5 is the root |\n|---:|:---|:---|:---|\n");
    auto kids = [&](int root) {
        vector<int> par(n + 1, -1), q = {root}; par[root] = 0;
        for (size_t h = 0; h < q.size(); ++h) for (int w : adj[q[h]]) if (par[w] < 0) { par[w] = q[h]; q.push_back(w); }
        vector<vector<int>> c(n + 1);
        for (int v = 1; v <= n; ++v) if (par[v] > 0) c[par[v]].push_back(v);
        return c;
    };
    auto c1 = kids(1), c5 = kids(5);
    auto show = [](const vector<int>& a) { if (a.empty()) return string("none (a leaf)"); string s; for (int x : a) s += (s.empty() ? "" : ", ") + to_string(x); return s; };
    for (int v = 1; v <= n; ++v) {
        string nb; for (int w : adj[v]) nb += (nb.empty() ? "" : ", ") + to_string(w);
        printf("| %d | %s | %s | %s |\n", v, nb.c_str(), show(c1[v]).c_str(), show(c5[v]).c_str());
    }
    auto leaves = [&](const vector<vector<int>>& c) { string r; for (int v = 1; v <= n; ++v) if (c[v].empty()) r += (r.empty() ? "" : ", ") + to_string(v); return r; };
    printf("\nLeaves with root 1: %s. Leaves with root 5: %s. The shape is the same; only the direction \"down\" changed.\n", leaves(c1).c_str(), leaves(c5).c_str());
}
