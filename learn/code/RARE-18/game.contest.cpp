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
// value of the zero-sum game with payoff matrix P, paid to the row player
double gameValue(const vector<vector<double>>& P) {
    int m = P.size(), n = P[0].size();
    double low = P[0][0];
    for (auto& row : P)
        for (double v : row) low = min(low, v);
    double shift = 1 - low;                      // makes every entry at least 1
    vector<vector<double>> A = P;
    for (auto& row : A)
        for (double& v : row) v += shift;
    vector<double> q, p;
    double total = maximise(A, vector<double>(m, 1), vector<double>(n, 1), q, p);
    return 1 / total - shift;
}
// [endregion]
int main() {
    int m, n;
    cin >> m >> n;
    vector<vector<double>> P(m, vector<double>(n));
    for (auto& row : P)
        for (double& v : row) cin >> v;
    double value = gameValue(P);
    printf("%.6f\n", fabs(value) < 5e-7 ? 0.0 : value);
}
