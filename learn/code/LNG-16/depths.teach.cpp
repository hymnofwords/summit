#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<vector<int>> child(n);
    for (int i = 1; i < n; ++i) { int p; cin >> p; child[p].push_back(i); }
    vector<int> depth(n, 0);
    function<void(int)> go = [&](int u) {
        for (int v : child[u]) { depth[v] = depth[u] + 1; go(v); }
    };
    go(0);
    for (int d : depth) cout << d << " ";
    cout << "\n";
}
