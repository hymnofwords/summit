#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m; scanf("%d %d", &n, &m);
    vector<vector<int>> a(n + 1, vector<int>(n + 1, 0));
    for (int i = 0; i < m; ++i) { int u, v; scanf("%d %d", &u, &v); a[u][v] = a[v][u] = 1; }
    vector<int> path = {1}, pre = {1}, post, vis(n + 1, 0);
    vis[1] = 1;
    while (!path.empty()) {
        int u = path.back(), pick = 0;
        for (int v = 1; v <= n && !pick; ++v) if (a[u][v] && !vis[v]) pick = v;
        if (pick) { vis[pick] = 1; pre.push_back(pick); path.push_back(pick); }
        else { post.push_back(u); path.pop_back(); }
    }
    for (size_t i = 0; i < pre.size(); ++i) printf("%d%c", pre[i], i + 1 < pre.size() ? ' ' : '\n');
    for (size_t i = 0; i < post.size(); ++i) printf("%d%c", post[i], i + 1 < post.size() ? ' ' : '\n');
}
