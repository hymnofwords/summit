#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// chance that at least k of the coins land heads
double atLeast(const vector<double>& p, int k) {
    int n = p.size();
    vector<double> d(n + 1, 0.0);
    d[0] = 1.0;
    for (int i = 0; i < n; ++i)
        for (int h = i + 1; h >= 0; --h)
            d[h] = d[h] * (1.0 - p[i]) + (h ? d[h - 1] * p[i] : 0.0);
    double total = 0;
    for (int h = n; h >= k; --h) total += d[h];
    return total;
}
// [endregion]
int main() {
    int n, k;
    cin >> n >> k;
    vector<double> p(n);
    for (double& x : p) cin >> x;
    printf("%.10f\n", atLeast(p, k));
}
