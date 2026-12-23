#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<int, 3>> e(m);
    for (auto& [u, v, w] : e) cin >> u >> v >> w;
    // every simple path from 0 to n-1, keeping the shortest ones
    ll best = LLONG_MAX;
    vector<vector<int>> paths;
    vector<int> used(n, 0), edges;
    function<void(int, ll)> go = [&](int v, ll len) {
        if (v == n - 1) {
            if (len < best) best = len, paths.clear();
            if (len == best) paths.push_back(edges);
            return;
        }
        used[v] = 1;
        for (int i = 0; i < m; ++i)
            if (e[i][0] == v && !used[e[i][1]]) {
                edges.push_back(i);
                go(e[i][1], len + e[i][2]);
                edges.pop_back();
            }
        used[v] = 0;
    };
    go(0, 0);
    cout << "v";
    for (int x = 0; x < n && !paths.empty(); ++x) {
        bool all = true;
        for (auto& p : paths) {
            bool seen = x == 0;
            for (int i : p) seen |= e[i][1] == x;
            all &= seen;
        }
        if (all) cout << " " << x;
    }
    cout << "\ne";
    for (int i = 0; i < m && !paths.empty(); ++i) {
        bool all = true;
        for (auto& p : paths) all &= find(p.begin(), p.end(), i) != p.end();
        if (all) cout << " " << i;
    }
    cout << "\n";
}
