#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// lexicographically smallest circuit using every directed edge once, starting at vertex 0; empty if none
vector<int> circuit(int n, vector<vector<int>> g) {
    vector<int> balance(n, 0), path, stack{0};
    size_t edges = 0;
    for (int v = 0; v < n; ++v) {
        sort(g[v].rbegin(), g[v].rend());          // pop_back now takes the smallest neighbour
        for (int to : g[v]) ++balance[v], --balance[to], ++edges;
    }
    for (int b : balance)
        if (b != 0) return {};
    while (!stack.empty()) {
        int v = stack.back();
        if (g[v].empty()) path.push_back(v), stack.pop_back();   // dead end: this vertex closes a loop
        else {
            int to = g[v].back();
            g[v].pop_back();
            stack.push_back(to);
        }
    }
    reverse(path.begin(), path.end());
    return path.size() == edges + 1 ? path : vector<int>{};
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n);
    while (m--) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
    }
    auto p = circuit(n, g);
    if (p.empty()) cout << "NO";
    else for (int v : p) cout << v << " ";
    cout << "\n";
}
