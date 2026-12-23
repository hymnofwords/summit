// Busiest road at each town, contest version: the same lists, fast input and one output call.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    // [region snippet]
    vector<vector<pair<int, int>>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        adj[u].emplace_back(v, w);
        adj[v].emplace_back(u, w);
    }
    string out;
    for (int v = 1; v <= n; ++v) {
        ll total = 0;
        pair<int, int> best = {0, 0};                       // (weight, -town): the larger weight wins, then the smaller town
        for (auto [to, w] : adj[v]) { total += w; best = max(best, make_pair(w, -to)); }
        out += to_string(total) + " " + to_string(best.first ? -best.second : 0) + "\n";
    }
    // [endregion]
    fputs(out.c_str(), stdout);
}
