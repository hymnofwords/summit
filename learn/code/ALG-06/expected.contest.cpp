#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// expected steps of a random walk from vertex 0 until it first reaches vertex n-1 (connected graph)
double hittingTime(int n, const vector<vector<int>>& g) {
    vector<vector<double>> a(n, vector<double>(n + 1, 0.0));
    for (int v = 0; v < n; ++v) {
        a[v][v] = 1;
        if (v == n - 1) continue;                       // E[target] = 0
        for (int to : g[v]) a[v][to] -= 1.0 / g[v].size();
        a[v][n] = 1;                                    // one step, then the neighbour's value
    }
    for (int c = 0; c < n; ++c) {
        int sel = c;
        for (int i = c + 1; i < n; ++i)
            if (fabs(a[i][c]) > fabs(a[sel][c])) sel = i;   // largest pivot keeps rounding small
        swap(a[sel], a[c]);
        for (int i = 0; i < n; ++i)
            if (i != c) {
                double f = a[i][c] / a[c][c];
                for (int j = c; j <= n; ++j) a[i][j] -= f * a[c][j];
            }
    }
    return a[0][n] / a[0][0];
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n);
    while (m--) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b), g[b].push_back(a);
    }
    printf("%.6f\n", hittingTime(n, g));
}
