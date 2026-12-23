#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, a, b, best = 0;
    cin >> n;
    vector<vector<int>> adj(n + 1);
    for (int i = 1; i < n; ++i) { cin >> a >> b; adj[a].push_back(b); adj[b].push_back(a); }
    for (int s = 1; s <= n; ++s) {
        function<void(int, int, int)> go = [&](int v, int p, int depth) {
            best = max(best, depth);
            for (int u : adj[v]) if (u != p) go(u, v, depth + 1);
        };
        go(s, 0, 0);
    }
    cout << best << " ok\n";
}
