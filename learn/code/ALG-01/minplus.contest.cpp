#include <bits/stdc++.h>
using namespace std;
// [region snippet]
const long long INF = LLONG_MAX / 4;
using Matrix = vector<vector<long long>>;
Matrix combine(const Matrix& a, const Matrix& b) {          // min over the middle node of a + b
    int n = a.size();
    Matrix c(n, vector<long long>(n, INF));
    for (int i = 0; i < n; ++i)
        for (int t = 0; t < n; ++t) {
            if (a[i][t] >= INF) continue;
            for (int j = 0; j < n; ++j)
                if (b[t][j] < INF) c[i][j] = min(c[i][j], a[i][t] + b[t][j]);
        }
    return c;
}
// cheapest walk with exactly k edges, or -1
long long cheapest(Matrix base, int a, int b, long long k) {
    int n = base.size();
    Matrix result(n, vector<long long>(n, INF));
    for (int i = 0; i < n; ++i) result[i][i] = 0;           // zero edges: stay put for free
    for (; k; k >>= 1) {
        if (k & 1) result = combine(result, base);
        if (k > 1) base = combine(base, base);
    }
    return result[a][b] >= INF ? -1 : result[a][b];
}
// [endregion]
int main() {
    int n, m, a, b;
    long long k;
    cin >> n >> m >> a >> b >> k;
    Matrix g(n, vector<long long>(n, INF));
    while (m--) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        g[u - 1][v - 1] = min(g[u - 1][v - 1], w);
    }
    cout << cheapest(g, a - 1, b - 1, k) << "\n";
}
