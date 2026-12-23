// Brute force: walk the path of every pair and add one to each town on it.
#include <bits/stdc++.h>
using namespace std;
int n;
vector<vector<int>> g;
bool dfs(int u, int p, int target, vector<int>& path) {
    path.push_back(u);
    if (u == target) return true;
    for (int v : g[u])
        if (v != p && dfs(v, u, target, path)) return true;
    path.pop_back();
    return false;
}
int main() {
    cin >> n;
    g.assign(n + 1, {});
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    vector<long long> uses(n + 1, 0);
    for (int a = 1; a <= n; ++a)
        for (int b = a + 1; b <= n; ++b) {
            vector<int> path;
            dfs(a, 0, b, path);
            for (int v : path) ++uses[v];
        }
    int who = 1;
    for (int v = 2; v <= n; ++v)
        if (uses[v] > uses[who]) who = v;
    cout << uses[who] << " " << who << "\n";
}
