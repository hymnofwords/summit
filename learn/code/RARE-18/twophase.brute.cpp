#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// every corner is the meeting point of n tight rows; try them all
bool best(vector<vector<double>> A, vector<double> b, const vector<double>& c, double& out) {
    int n = c.size();
    for (int j = 0; j < n; ++j) {
        vector<double> row(n, 0);
        row[j] = -1;
        A.push_back(row), b.push_back(0);
    }
    int m = b.size();
    bool found = false;
    for (int mask = 0; mask < (1 << m); ++mask) {
        if (__builtin_popcount(mask) != n) continue;
        vector<vector<double>> g;
        for (int i = 0; i < m; ++i)
            if (mask >> i & 1) g.push_back(A[i]), g.back().push_back(b[i]);
        bool ok = true;
        for (int col = 0; col < n && ok; ++col) {
            int p = col;
            for (int i = col + 1; i < n; ++i)
                if (fabs(g[i][col]) > fabs(g[p][col])) p = i;
            if (fabs(g[p][col]) < 1e-9) { ok = false; break; }
            swap(g[p], g[col]);
            for (int i = 0; i < n; ++i) {
                if (i == col) continue;
                double f = g[i][col] / g[col][col];
                for (int j = col; j <= n; ++j) g[i][j] -= f * g[col][j];
            }
        }
        if (!ok) continue;
        vector<double> x(n);
        for (int j = 0; j < n; ++j) x[j] = g[j][n] / g[j][j];
        for (int i = 0; i < m && ok; ++i) {
            double s = 0;
            for (int j = 0; j < n; ++j) s += A[i][j] * x[j];
            ok = s <= b[i] + 1e-7;
        }
        if (!ok) continue;
        double v = 0;
        for (int j = 0; j < n; ++j) v += c[j] * x[j];
        if (!found || v > out) out = v, found = true;
    }
    return found;
}
int main() {
    int n, m;
    cin >> n >> m;
    vector<double> c(n), b(m);
    for (double& v : c) cin >> v;
    vector<vector<double>> A(m, vector<double>(n));
    for (int i = 0; i < m; ++i) {
        for (double& v : A[i]) cin >> v;
        cin >> b[i];
    }
    double v = 0;
    if (best(A, b, c, v)) printf("%.6f\n", fabs(v) < 5e-7 ? 0.0 : v);
    else puts("infeasible");
}
