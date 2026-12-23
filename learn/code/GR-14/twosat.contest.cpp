#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// satisfiable? each clause (a or b); literal 2x means x true, 2x+1 means x false
bool satisfiable(int vars, const vector<pair<int, int>>& clauses) {
    int n = 2 * vars;
    vector<vector<int>> g(n);
    for (auto [a, b] : clauses) {
        g[a ^ 1].push_back(b);          // if a is false then b
        g[b ^ 1].push_back(a);
    }
    vector<int> index(n, -1), low(n), comp(n, -1), st;
    int timer = 0, count = 0;
    function<void(int)> dfs = [&](int v) {
        index[v] = low[v] = timer++;
        st.push_back(v);
        for (int to : g[v]) {
            if (index[to] < 0) dfs(to), low[v] = min(low[v], low[to]);
            else if (comp[to] < 0) low[v] = min(low[v], index[to]);
        }
        if (low[v] == index[v]) {
            int u;
            do {
                u = st.back();
                st.pop_back();
                comp[u] = count;
            } while (u != v);
            ++count;
        }
    };
    for (int v = 0; v < n; ++v)
        if (index[v] < 0) dfs(v);
    for (int x = 0; x < vars; ++x)
        if (comp[2 * x] == comp[2 * x + 1]) return false;
    return true;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> c(m);
    for (auto& [a, b] : c) cin >> a >> b;
    cout << (satisfiable(n, c) ? "YES" : "NO") << "\n";
}
