#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// try every choice of one incoming edge per non-root vertex
int main() {
    int n, m, root;
    cin >> n >> m >> root;
    vector<vector<pair<int, ll>>> in(n);
    while (m--) {
        int a, b;
        ll w;
        cin >> a >> b >> w;
        if (a != b && b != root) in[b].push_back({a, w});
    }
    ll best = -1;
    vector<int> parent(n, -1);
    function<void(int, ll)> go = [&](int v, ll sum) {
        if (v == n) {
            for (int x = 0; x < n; ++x) {
                int u = x;
                for (int s = 0; s < n && u != root; ++s) u = parent[u];
                if (u != root) return;
            }
            if (best < 0 || sum < best) best = sum;
            return;
        }
        if (v == root) return go(v + 1, sum);
        for (auto [a, w] : in[v]) parent[v] = a, go(v + 1, sum + w);
    };
    go(0, 0);
    if (best < 0) cout << best << "\n";
    else cout << best << " OK\n";
}
