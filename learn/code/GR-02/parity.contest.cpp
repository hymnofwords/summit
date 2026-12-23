// Consistent statements, contest version: breadth-first search with the same forced-team rule.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<pair<int, int>>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b, s;
        scanf("%d %d %d", &a, &b, &s);
        adj[a].push_back({b, s});
        adj[b].push_back({a, s});
    }
    // [region snippet]
    vector<int> team(n + 1, -1);
    bool ok = true;
    for (int s = 1; s <= n; ++s) {
        if (team[s] != -1) continue;
        team[s] = 0;
        vector<int> queue = {s};
        for (size_t head = 0; head < queue.size(); ++head) {
            int v = queue[head];
            for (auto [w, different] : adj[v]) {
                if (team[w] == -1) { team[w] = team[v] ^ different; queue.push_back(w); }
                else if (team[w] != (team[v] ^ different)) ok = false;
            }
        }
    }
    // [endregion]
    puts(ok ? "YES" : "NO");
}
