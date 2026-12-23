// Centre of a tree, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    // [region snippet]
    vector<int> d(n + 1), p(n + 1);
    auto bfs = [&](int s) {
        fill(d.begin(), d.end(), -1);
        vector<int> q = {s};
        d[s] = 0, p[s] = 0;
        for (size_t i = 0; i < q.size(); ++i)
            for (int v : g[q[i]])
                if (d[v] < 0) d[v] = d[q[i]] + 1, p[v] = q[i], q.push_back(v);
        return q.back();                                    // the last town reached is a farthest one
    };
    int a = bfs(bfs(1)), D = d[a];                          // a, then the other end of a longest path
    vector<int> path;
    for (int v = a; v; v = p[v]) path.push_back(v);
    vector<int> mid = {path[D / 2]};
    if (D % 2) mid.push_back(path[D / 2 + 1]);
    sort(mid.begin(), mid.end());
    // [endregion]
    for (size_t i = 0; i < mid.size(); ++i) printf("%d%c", mid[i], i + 1 < mid.size() ? ' ' : '\n');
}
