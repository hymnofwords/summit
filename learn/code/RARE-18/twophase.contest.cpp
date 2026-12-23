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
// maximise c.x with A x <= b, x >= 0, any sign of b, bounded. false means no point satisfies the rows.
bool solveLp(const vector<vector<double>>& A, const vector<double>& b, const vector<double>& c, double& value) {
    int m = b.size(), n = c.size(), art = n + m;
    Tableau T(m, art + 1);
    int worst = 0;
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) T.t[i][j] = A[i][j];
        T.t[i][n + i] = 1;
        T.t[i][art] = -1;                        // the artificial variable loosens every row
        T.t[i][art + 1] = b[i];
        T.basis[i] = n + i;
        if (b[i] < b[worst]) worst = i;
    }
    if (b[worst] < -EPS) {                       // phase one: drive the artificial variable to zero
        T.t[m][art] = 1;
        T.pivot(worst, art);
        T.run();
        if (T.t[m][art + 1] < -1e-7) return false;
        for (int i = 0; i < m; ++i) {
            if (T.basis[i] != art) continue;
            for (int j = 0; j < art; ++j)
                if (fabs(T.t[i][j]) > EPS) { T.pivot(i, j); break; }
        }
    }
    for (int i = 0; i <= m; ++i) T.t[i][art] = 0;
    fill(T.t[m].begin(), T.t[m].end(), 0);       // phase two: the real objective
    for (int j = 0; j < n; ++j) T.t[m][j] = -c[j];
    for (int i = 0; i < m; ++i) {
        int v = T.basis[i];
        if (v >= n || c[v] == 0) continue;
        for (int j = 0; j <= art + 1; ++j) T.t[m][j] += c[v] * T.t[i][j];
    }
    T.run();
    value = T.t[m][art + 1];
    return true;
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
    double value = 0;
    if (solveLp(A, b, c, value)) printf("%.6f\n", value + (fabs(value) < 5e-7 ? -value : 0));
    else puts("infeasible");
}
