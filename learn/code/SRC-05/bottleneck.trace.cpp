#include <bits/stdc++.h>
using namespace std;
// Six towns 0..5. For each limit W: are towns 0 and 5 joined by roads of weight at most W?
int main() {
    struct R { int a, b, w; };
    vector<R> roads = {{0, 1, 4}, {1, 2, 7}, {0, 3, 5}, {3, 4, 9}, {4, 5, 6}, {2, 5, 8}, {1, 4, 3}};
    cout << "| limit W | roads allowed | reach from town 0 | town 5 reached? |\n|---:|---|---|:---:|\n";
    for (int W = 3; W <= 9; ++W) {
        string allowed;
        vector<vector<int>> adj(6);
        for (auto& r : roads) if (r.w <= W) { allowed += (allowed.empty() ? "" : ", ") + to_string(r.a) + "-" + to_string(r.b); adj[r.a].push_back(r.b); adj[r.b].push_back(r.a); }
        vector<int> seen(6, 0), order;
        queue<int> q; q.push(0); seen[0] = 1;
        while (!q.empty()) { int v = q.front(); q.pop(); order.push_back(v); for (int u : adj[v]) if (!seen[u]) { seen[u] = 1; q.push(u); } }
        sort(order.begin(), order.end());
        string reach;
        for (int v : order) reach += (reach.empty() ? "" : " ") + to_string(v);
        cout << "| " << W << " | " << allowed << " | " << reach << " | " << (seen[5] ? "yes" : "no") << " |\n";
    }
}
