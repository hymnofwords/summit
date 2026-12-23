#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// largest independent set of a bipartite graph (left 0..a-1, right 0..b-1), built by Konig's theorem
pair<vector<int>, vector<int>> independentSet(int a, int b, const vector<vector<int>>& g) {
    vector<int> matchR(b, -1), matchL(a, -1);
    function<bool(int, vector<char>&)> aug = [&](int u, vector<char>& seen) {
        for (int v : g[u])
            if (!seen[v]) {
                seen[v] = 1;
                if (matchR[v] < 0 || aug(matchR[v], seen)) { matchR[v] = u, matchL[u] = v; return true; }
            }
        return false;
    };
    for (int u = 0; u < a; ++u) {
        vector<char> seen(b, 0);
        aug(u, seen);
    }
    vector<char> zl(a, 0), zr(b, 0);                  // reachable by alternating paths from free left
    function<void(int)> walk = [&](int u) {
        zl[u] = 1;
        for (int v : g[u])
            if (!zr[v]) {
                zr[v] = 1;
                if (matchR[v] >= 0 && !zl[matchR[v]]) walk(matchR[v]);
            }
    };
    for (int u = 0; u < a; ++u)
        if (matchL[u] < 0) walk(u);
    vector<int> left, right;                          // reached left vertices and unreached right ones
    for (int u = 0; u < a; ++u)
        if (zl[u]) left.push_back(u);
    for (int v = 0; v < b; ++v)
        if (!zr[v]) right.push_back(v);
    return {left, right};
}
// [endregion]
int main() {
    int a, b, m;
    cin >> a >> b >> m;
    vector<vector<int>> g(a);
    vector<pair<int, int>> es(m);
    for (auto& [u, v] : es) cin >> u >> v, g[u].push_back(v);
    auto [l, r] = independentSet(a, b, g);
    set<int> sl(l.begin(), l.end()), sr(r.begin(), r.end());
    bool ok = true;
    for (auto [u, v] : es) ok &= !(sl.count(u) && sr.count(v));
    cout << (ok ? (int)(l.size() + r.size()) : -1) << "\n";
}
