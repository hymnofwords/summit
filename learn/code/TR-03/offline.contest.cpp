#include <bits/stdc++.h>
using namespace std;
vector<int> offlineLca(int n, const vector<vector<int>>& g, const vector<pair<int, int>>& queries) {
    vector<vector<int>> at(n + 1);                 // query numbers that touch each node
    for (size_t i = 0; i < queries.size(); ++i) {
        at[queries[i].first].push_back(i);
        at[queries[i].second].push_back(i);
    }
    vector<int> dsu(n + 1), ans(queries.size()), seen(n + 1);
    iota(dsu.begin(), dsu.end(), 0);
    function<int(int)> find = [&](int x) { return dsu[x] == x ? x : dsu[x] = find(dsu[x]); };
    function<void(int, int)> dfs = [&](int v, int p) {
        seen[v] = 1;
        for (int to : g[v])
            if (to != p) { dfs(to, v); dsu[to] = v; }          // the finished child joins its parent
        for (int i : at[v]) {
            int other = queries[i].first ^ queries[i].second ^ v;
            if (seen[other]) ans[i] = find(other);
        }
    };
    dfs(1, 0);
    return ans;
}
int main() {
    int n, q;
    cin >> n;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) { int a, b; cin >> a >> b; g[a].push_back(b); g[b].push_back(a); }
    cin >> q;
    vector<pair<int, int>> queries(q);
    for (auto& [a, b] : queries) cin >> a >> b;
    // [region snippet]
    vector<int> answers = offlineLca(n, g, queries);
    for (int c : answers) cout << c << "\n";
    // [endregion]
}
