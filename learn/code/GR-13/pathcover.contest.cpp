#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// fewest vertex-disjoint paths covering every vertex of a DAG: n minus a maximum matching
int minPathCover(int n, const vector<vector<int>>& g) {
    vector<int> owner(n, -1);                         // owner[v] = the vertex that precedes v
    function<bool(int, vector<char>&)> aug = [&](int u, vector<char>& seen) {
        for (int v : g[u])
            if (!seen[v]) {
                seen[v] = 1;
                if (owner[v] < 0 || aug(owner[v], seen)) { owner[v] = u; return true; }
            }
        return false;
    };
    int matched = 0;
    for (int u = 0; u < n; ++u) {
        vector<char> seen(n, 0);
        matched += aug(u, seen);
    }
    return n - matched;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n);
    while (m--) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
    }
    cout << minPathCover(n, g) << "\n";
}
