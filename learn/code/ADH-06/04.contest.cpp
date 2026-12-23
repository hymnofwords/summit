#include <bits/stdc++.h>
using namespace std;

// [region solve]
// O(n + m*maxdeg) with a work list; bal[v] = foes beside v minus foes across.
vector<int> split(const vector<vector<int>>& g) {
    int n = ssize(g);
    vector<int> side(n), bal(n), todo;
    for (int v = 0; v < n; ++v)
        if ((bal[v] = ssize(g[v])) > 0) todo.push_back(v);
    while (!todo.empty()) {
        int v = todo.back();
        todo.pop_back();
        if (bal[v] <= 0) continue;                  // stale entry
        side[v] ^= 1;
        bal[v] = -bal[v];
        for (int u : g[v]) {
            bal[u] += side[u] == side[v] ? 2 : -2;
            if (bal[u] > 0) todo.push_back(u);
        }
    }
    return side;
}
// [endregion]

#ifndef NO_MAIN
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n);
    for (int u, v; m--;) cin >> u >> v, g[u - 1].push_back(v - 1), g[v - 1].push_back(u - 1);
    for (int s : split(g)) printf("%d ", s + 1);
    puts("");
}
#endif
