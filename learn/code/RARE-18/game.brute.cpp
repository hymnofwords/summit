#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int m, n;
    cin >> m >> n;                          // m is 2
    vector<vector<double>> P(m, vector<double>(n));
    for (auto& row : P)
        for (double& v : row) cin >> v;
    vector<double> ps{0, 1};                 // the best mix is at an end or where two columns cross
    for (int j = 0; j < n; ++j)
        for (int k = 0; k < n; ++k) {
            double d = (P[0][j] - P[1][j]) - (P[0][k] - P[1][k]);
            if (fabs(d) < 1e-9) continue;
            double p = (P[1][k] - P[1][j]) / d;
            if (p >= 0 && p <= 1) ps.push_back(p);
        }
    double out = -1e18;
    for (double p : ps) {
        double low = 1e18;
        for (int j = 0; j < n; ++j) low = min(low, p * P[0][j] + (1 - p) * P[1][j]);
        out = max(out, low);
    }
    printf("%.6f\n", fabs(out) < 5e-7 ? 0.0 : out);
}
