#include <bits/stdc++.h>
using namespace std;
// Shortest path in a DAG with negative costs: 1>2 (4), 1>3 (2), 3>2 (-3), 2>4 (2), 3>4 (6), 4>5 (-1), 3>5 (5).
int main() {
    struct E { int a, b, c; };
    vector<E> es = {{1, 2, 4}, {1, 3, 2}, {3, 2, -3}, {2, 4, 2}, {3, 4, 6}, {4, 5, -1}, {3, 5, 5}};
    int n = 5;
    vector<vector<pair<int, int>>> adj(n + 1);
    vector<int> indeg(n + 1, 0);
    for (auto e : es) { adj[e.a].push_back({e.b, e.c}); ++indeg[e.b]; }
    queue<int> q; for (int v = 1; v <= n; ++v) if (!indeg[v]) q.push(v);
    vector<int> order;
    while (!q.empty()) { int v = q.front(); q.pop(); order.push_back(v); for (auto [u, c] : adj[v]) if (--indeg[u] == 0) q.push(u); }
    string os; for (int v : order) os += to_string(v) + " ";
    printf("One-way roads (from to cost): 1 2 4, 1 3 2, 3 2 -3, 2 4 2, 3 4 6, 4 5 -1, 3 5 5.\n\nTopological order found by removing towns with no incoming road: %s\n\n| step | town | roads relaxed | distances of towns 1 to 5 |\n|:---:|:---:|:---|:---|\n", os.c_str());
    const long long INF = LLONG_MAX / 4;
    vector<long long> d(n + 1, INF); d[1] = 0;
    int step = 0;
    for (int v : order) {
        string what;
        if (d[v] < INF) for (auto [u, c] : adj[v]) if (d[v] + c < d[u]) { d[u] = d[v] + c; what += to_string(v) + ">" + to_string(u) + "=" + to_string(d[u]) + " "; }
        string st; for (int x = 1; x <= n; ++x) st += (d[x] >= INF ? string("inf") : to_string(d[x])) + " ";
        printf("| %d | %d | %s | %s |\n", ++step, v, what.empty() ? "nothing improves" : what.c_str(), st.c_str());
    }
    printf("\nEach town is processed once, after every road into it has been relaxed. Town 2 is first set to 4 by town 1 and improved to -1 by town 3 before town 2 is processed, because town 3 comes earlier in the order. The cheapest cost to town 5 is 0, through towns 1, 3, 2, 4, 5 (2 - 3 + 2 - 1).\n");
}
