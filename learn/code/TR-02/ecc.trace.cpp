#include <bits/stdc++.h>
using namespace std;
const vector<pair<int, int>> E = {{1, 2}, {1, 3}, {2, 4}, {2, 5}, {5, 6}, {5, 7}, {3, 8}, {8, 9}};
const int N = 9;
vector<vector<int>> g(N + 1);
vector<int> bfs(int s) {
    vector<int> d(N + 1, -1), q = {s};
    d[s] = 0;
    for (size_t i = 0; i < q.size(); ++i)
        for (int v : g[q[i]])
            if (d[v] < 0) d[v] = d[q[i]] + 1, q.push_back(v);
    return d;
}
int main() {
    for (auto [a, b] : E) g[a].push_back(b), g[b].push_back(a);
    for (int v = 1; v <= N; ++v) sort(g[v].begin(), g[v].end());
    auto d0 = bfs(1);
    int a = int(max_element(d0.begin() + 1, d0.end()) - d0.begin());
    auto da = bfs(a);
    int b = int(max_element(da.begin() + 1, da.end()) - da.begin());
    auto db = bfs(b);
    printf("The two ends of a longest path are towns %d and %d. For every town the farthest town is one of them.\n\n", a, b);
    printf("| town | distance to %d | distance to %d | farthest distance (larger of the two) |\n|:---:|:---:|:---:|:---:|\n", a, b);
    vector<int> ecc(N + 1);
    for (int v = 1; v <= N; ++v) {
        ecc[v] = max(da[v], db[v]);
        printf("| %d | %d | %d | %d |\n", v, da[v], db[v], ecc[v]);
    }
    int radius = *min_element(ecc.begin() + 1, ecc.end());
    printf("\nThe smallest farthest distance is %d, reached only by town 1: that town is the centre.\n\n", radius);
    printf("How many towns have their farthest town within k roads:\n\n| k | 2 | 3 | 4 | 5 | 6 |\n|:---|:---:|:---:|:---:|:---:|:---:|\n| towns | ");
    for (int k = 2; k <= 6; ++k) printf("%d | ", (int)count_if(ecc.begin() + 1, ecc.end(), [&](int x) { return x <= k; }));
    printf("\n\n");
    // up/down check
    vector<int> par(N + 1, 0), ord = {1};
    for (size_t i = 0; i < ord.size(); ++i)
        for (int v : g[ord[i]])
            if (v != par[ord[i]]) par[v] = ord[i], ord.push_back(v);
    vector<int> down(N + 1, 0), up(N + 1, 0);
    vector<array<int, 2>> top(N + 1, {0, 0});               // two largest values of (child's down + 1)
    for (int i = N - 1; i > 0; --i) {
        int v = ord[i], p = par[v], x = down[v] + 1;
        if (x > top[p][0]) top[p][1] = top[p][0], top[p][0] = x;
        else if (x > top[p][1]) top[p][1] = x;
        down[p] = top[p][0];
    }
    printf("The same numbers by two sweeps over the tree rooted at 1. `down` is the longest path that starts at the town and goes into its subtree; `up` is the longest path that starts by stepping to the parent.\n\n");
    printf("| town | down | up | max(down, up) | agrees with the table above |\n|:---:|:---:|:---:|:---:|:---:|\n");
    printf("| 1 | %d | 0 | %d | %s |\n", down[1], down[1], down[1] == ecc[1] ? "yes" : "NO");
    for (int i = 1; i < N; ++i) {
        int v = ord[i], p = par[v];
        int sibling = (down[v] + 1 == top[p][0]) ? top[p][1] : top[p][0];   // best chain at the parent that avoids v
        up[v] = 1 + max(up[p], sibling);
        int e = max(down[v], up[v]);
        printf("| %d | %d | %d | %d | %s |\n", v, down[v], up[v], e, e == ecc[v] ? "yes" : "NO");
    }
    printf("\nThe table shows the second method on the same tree. It needs no second search, and it keeps working when the roads carry values that may be negative, where the two-passes trick fails.\n");
}
