#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
const double EPS = 1e-9;
struct Tableau {
    int rows, cols;                    // constraint rows and variable columns
    vector<vector<double>> t;          // last row is the objective, last column the right side
    vector<int> basis;                 // which variable each row currently defines
    Tableau(int constraints, int variables)
        : rows(constraints), cols(variables), t(rows + 1, vector<double>(cols + 1, 0)), basis(rows, -1) {}
    void pivot(int r, int c) {
        double p = t[r][c];
        for (double& v : t[r]) v /= p;
        for (int i = 0; i <= rows; ++i) {
            if (i == r || fabs(t[i][c]) <= EPS) continue;
            double f = t[i][c];
            for (int j = 0; j <= cols; ++j) t[i][j] -= f * t[r][j];
        }
        basis[r] = c;
    }
    bool run() {                       // false means the objective has no upper limit
        while (true) {
            int c = -1;
            for (int j = 0; j < cols && c < 0; ++j)
                if (t[rows][j] < -EPS) c = j;               // Bland: smallest index enters
            if (c < 0) return true;
            int r = -1;
            for (int i = 0; i < rows; ++i) {
                if (t[i][c] <= EPS) continue;
                if (r < 0) { r = i; continue; }
                double d = t[i][cols] / t[i][c] - t[r][cols] / t[r][c];
                if (d < -EPS || (d < EPS && basis[i] < basis[r])) r = i;
            }
            if (r < 0) return false;
            pivot(r, c);
        }
    }
};
// maximise c.x with A x <= b, x >= 0, every b[i] >= 0, bounded. Fills x and the prices y.
double maximise(const vector<vector<double>>& A, const vector<double>& b, const vector<double>& c,
                vector<double>& x, vector<double>& y) {
    int m = b.size(), n = c.size();
    Tableau T(m, n + m);
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) T.t[i][j] = A[i][j];
        T.t[i][n + i] = 1;                       // slack: the unused part of resource i
        T.t[i][n + m] = b[i];
        T.basis[i] = n + i;
    }
    for (int j = 0; j < n; ++j) T.t[m][j] = -c[j];
    T.run();
    x.assign(n, 0), y.assign(m, 0);
    for (int i = 0; i < m; ++i)
        if (T.basis[i] < n) x[T.basis[i]] = T.t[i][n + m];
    for (int i = 0; i < m; ++i) y[i] = T.t[m][n + i];   // objective row under the slacks
    return T.t[m][n + m];
}
// [endregion]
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
    vector<double> x, y;
    double value = maximise(A, b, c, x, y);
    double bound = 0;
    for (int i = 0; i < m; ++i) bound += b[i] * y[i];
    printf("%.6f %.6f\n", value + 0.0, bound + 0.0);
}
