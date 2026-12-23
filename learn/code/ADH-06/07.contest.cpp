#include <bits/stdc++.h>
using namespace std;

// [region solve]
// O(n). Numbers are vertices, cards are edges; every component needs as many of each.
bool solve(const vector<pair<int, int>>& e, vector<int>& up) {
    int n = ssize(e);
    vector<vector<int>> g(n);
    for (int i = 0; i < n; ++i) g[e[i].first].push_back(i), g[e[i].second].push_back(i);
    up.assign(n, -1);
    vector<bool> seen(n);
    vector<int> par(n, -1);                      // the card that joins v to its parent
    for (int root = 0; root < n; ++root) {
        if (seen[root]) continue;
        vector<int> comp{root};                  // breadth-first tree of the component
        seen[root] = true;
        int extra = -1, extraAt = -1, sides = 0;
        for (int k = 0; k < ssize(comp); ++k) {
            int v = comp[k];
            sides += ssize(g[v]);
            for (int i : g[v]) {
                int u = e[i].first ^ e[i].second ^ v;
                if (i == par[v]) continue;
                if (!seen[u]) seen[u] = true, par[u] = i, comp.push_back(u);
                else extra = i, extraAt = v;     // the one card that closes the ring
            }
        }
        if (sides != 2 * ssize(comp)) return false;
        up[extra] = extraAt;                     // the ring card shows one end ...
        for (int v = extraAt; par[v] >= 0;) {    // ... so the path to the root shifts up
            int i = par[v], u = e[i].first ^ e[i].second ^ v;
            up[i] = u;
            v = u;
        }
        for (int v : comp)                       // every other tree card shows its child
            if (par[v] >= 0 && up[par[v]] < 0) up[par[v]] = v;
    }
    return true;
}
// [endregion]

#ifndef NO_MAIN
int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> e(n);
    for (auto& [a, b] : e) cin >> a >> b, --a, --b;
    vector<int> up;
    if (!solve(e, up)) { puts("NO"); return 0; }
    puts("YES");
    for (int v : up) printf("%d ", v + 1);
    puts("");
}
#endif
