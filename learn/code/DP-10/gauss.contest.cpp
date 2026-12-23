#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// expected steps of a random walk from each vertex of a connected graph until it reaches target
vector<double> expectedSteps(const vector<vector<int>>& g, int target) {
    int n = g.size();
    vector<vector<double>> a(n, vector<double>(n + 1, 0));
    for (int v = 0; v < n; ++v) {
        a[v][v] = 1;
        if (v == target) continue;                              // E[target] = 0
        for (int u : g[v]) a[v][u] -= 1.0 / g[v].size();
        a[v][n] = 1;                                            // one step is always spent
    }
    for (int col = 0; col < n; ++col) {
        int pivot = col;
        for (int r = col + 1; r < n; ++r)
            if (fabs(a[r][col]) > fabs(a[pivot][col])) pivot = r;
        swap(a[col], a[pivot]);
        for (int r = 0; r < n; ++r) {
            if (r == col) continue;
            double f = a[r][col] / a[col][col];
            for (int c = col; c <= n; ++c) a[r][c] -= f * a[col][c];
        }
    }
    vector<double> e(n);
    for (int v = 0; v < n; ++v) e[v] = a[v][n] / a[v][v];
    return e;
}
// [endregion]
int main() {
    int n, m, target;
    cin >> n >> m >> target;
    vector<vector<int>> g(n);
    while (m--) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b), g[b].push_back(a);
    }
    for (double x : expectedSteps(g, target)) printf("%.4f ", x);
    puts("");
}
