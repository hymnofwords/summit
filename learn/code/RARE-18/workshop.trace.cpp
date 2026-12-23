#include <bits/stdc++.h>
using namespace std;
using ll = long long;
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
int main() {
    Tableau T(3, 5);
    double a[3][2] = {{2, 1}, {1, 1}, {1, 0}}, b[3] = {10, 7, 4};
    vector<string> name{"x", "y", "oven", "flour", "tins"};
    for (int i = 0; i < 3; ++i) T.t[i][0] = a[i][0], T.t[i][1] = a[i][1], T.t[i][2 + i] = 1, T.t[i][5] = b[i], T.basis[i] = 2 + i;
    T.t[3][0] = -4, T.t[3][1] = -3;
    puts("| pivot | values of the basic variables | profit |\n|:---:|:---|:---:|");
    auto show = [&](int step) {
        printf("| %d |", step);
        for (int i = 0; i < T.rows; ++i) printf(" %s = %g;", name[T.basis[i]].c_str(), T.t[i][T.cols]);
        printf(" | %g |\n", T.t[T.rows][T.cols] + 0.0);
    };
    show(0);
    for (int step = 1; step <= 3; ++step) {
        int c = -1;
        for (int j = 0; j < T.cols && c < 0; ++j)
            if (T.t[T.rows][j] < -EPS) c = j;
        int r = -1;
        for (int i = 0; i < T.rows; ++i)
            if (T.t[i][c] > EPS && (r < 0 || T.t[i][5] / T.t[i][c] < T.t[r][5] / T.t[r][c])) r = i;
        T.pivot(r, c);
        show(step);
    }
    printf("\nPrices under the three slacks: oven %g, flour %g, tins %g.\n", T.t[3][2] + 0.0, T.t[3][3] + 0.0, T.t[3][4] + 0.0);
}
