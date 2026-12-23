// Brute force: recursive depth-first search on an adjacency matrix.
#include <bits/stdc++.h>
using namespace std;
int n;
bool need[10][10], seen[10];
vector<int> plan;
void dfs(int v) {
    seen[v] = true;
    for (int u = 1; u <= n; ++u)
        if (need[u][v] && !seen[u]) dfs(u);
    plan.push_back(v);
}
int main() {
    int m, t;
    cin >> n >> m >> t;
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        need[a][b] = true;
    }
    dfs(t);
    cout << plan.size() << "\n";
    for (size_t i = 0; i < plan.size(); ++i) cout << plan[i] << (i + 1 < plan.size() ? ' ' : '\n');
}
