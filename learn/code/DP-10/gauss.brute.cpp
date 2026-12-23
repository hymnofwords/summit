#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m, target;
    cin >> n >> m >> target;
    vector<vector<int>> g(n);
    while (m--) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b), g[b].push_back(a);
    }
    vector<double> e(n, 0);
    for (double change = 1; change > 1e-12;) {
        change = 0;
        for (int v = 0; v < n; ++v) {
            if (v == target) continue;
            double s = 0;
            for (int u : g[v]) s += e[u];
            double x = 1 + s / g[v].size();
            change = max(change, fabs(x - e[v]));
            e[v] = x;
        }
    }
    for (double x : e) printf("%.4f ", x);
    puts("");
}
