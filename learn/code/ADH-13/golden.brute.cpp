#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<pair<double, double>> t(n);
    for (auto& [c, w] : t) cin >> c >> w;
    double best = 1e300;
    for (auto [x, unused] : t) {                             // a minimum of this function sits at some town
        double total = 0;
        for (auto [c, w] : t) total += w * fabs(x - c);
        best = min(best, total);
    }
    cout << fixed << setprecision(9) << best << "\nok\n";
}
