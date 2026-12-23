#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<vector<pair<int, int>>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back({v, i});
        g[v].push_back({u, i});
    }
    int k;
    cin >> k;
    vector<int> odd(n + 1);
    for (int v; k--;) cin >> v, odd[v] = 1;
    vector<int> order{1}, up(n + 1), road(n + 1);
    for (int h = 0; h < ssize(order); ++h) {
        int v = order[h];
        for (auto [u, id] : g[v])
            if (u != up[v]) up[u] = v, road[u] = id, order.push_back(u);
    }
    vector<int> chosen;
    for (int h = n - 1; h > 0; --h) {               // children before parents
        int v = order[h];
        if (odd[v]) chosen.push_back(road[v]), odd[up[v]] ^= 1;
    }
    if (odd[1]) { puts("-1"); return 0; }
    ranges::sort(chosen);
    printf("%zu\n", chosen.size());
    for (int id : chosen) printf("%d ", id);
    puts("");
}
