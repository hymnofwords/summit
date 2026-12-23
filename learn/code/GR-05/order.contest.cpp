// Order of joining, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<pair<int, int>>> g(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b, w;
        scanf("%d %d %d", &a, &b, &w);
        g[a].push_back({b, w});
        g[b].push_back({a, w});
    }
    // [region snippet]
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    vector<char> in(n + 1, 0);
    vector<int> order;
    pq.push({0, 1});
    while (!pq.empty()) {
        int v = pq.top().second;
        pq.pop();
        if (in[v]) continue;
        in[v] = 1;
        order.push_back(v);
        for (auto [u, w] : g[v])
            if (!in[u]) pq.push({w, u});
    }
    // [endregion]
    for (size_t i = 0; i < order.size(); ++i) printf("%d%c", order[i], i + 1 < order.size() ? ' ' : '\n');
}
