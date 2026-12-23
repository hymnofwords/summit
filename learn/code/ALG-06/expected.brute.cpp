#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n);
    while (m--) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b), g[b].push_back(a);
    }
    vector<double> e(n, 0);
    for (int it = 0; it < 20000; ++it)
        for (int v = 0; v + 1 < n; ++v) {
            double s = 0;
            for (int to : g[v]) s += e[to];
            e[v] = 1 + s / g[v].size();
        }
    printf("%.6f\n", e[0]);
}
