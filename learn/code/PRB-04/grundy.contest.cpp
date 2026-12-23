#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// tokens on a directed acyclic graph (edges go from smaller to larger vertex); move one token along an edge
bool firstWins(const vector<vector<int>>& g, const vector<int>& tokens) {
    int n = g.size();
    vector<int> grundy(n, 0);
    for (int v = n - 1; v >= 0; --v) {                      // successors are already known
        vector<char> seen(g[v].size() + 1, 0);
        for (int to : g[v])
            if (grundy[to] <= (int)g[v].size()) seen[grundy[to]] = 1;
        while (seen[grundy[v]]) ++grundy[v];                // smallest value not reachable
    }
    int x = 0;
    for (int v : tokens) x ^= grundy[v];
    return x != 0;
}
// [endregion]
int main() {
    int n, e, k;
    cin >> n >> e >> k;
    vector<vector<int>> g(n);
    while (e--) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
    }
    vector<int> t(k);
    for (int& v : t) cin >> v;
    cout << (firstWins(g, t) ? "First" : "Second") << "\n";
}
