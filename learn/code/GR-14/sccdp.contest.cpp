#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// most coins collectable on one walk in a directed graph: condense SCCs, then DP on the DAG
ll bestWalk(int n, const vector<vector<int>>& g, const vector<ll>& coin) {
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
    vector<ll> total(count, 0), dp(count, 0);
    vector<vector<int>> members(count);
    for (int v = 0; v < n; ++v) total[comp[v]] += coin[v], members[comp[v]].push_back(v);
    for (int c = 0; c < count; ++c) {          // components are numbered in reverse topological order
        ll after = 0;
        for (int v : members[c])
            for (int to : g[v])
                if (comp[to] != c) after = max(after, dp[comp[to]]);
        dp[c] = total[c] + after;
    }
    return *max_element(dp.begin(), dp.end());
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<ll> coin(n);
    for (ll& x : coin) cin >> x;
    vector<vector<int>> g(n);
    while (m--) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
    }
    cout << bestWalk(n, g, coin) << "\n";
}
