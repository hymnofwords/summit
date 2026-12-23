#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int f, t;
    cin >> f >> t;
    // try every threshold at every step
    double value = 0;
    for (int r = 0; r < t; ++r) {
        double best = 0;
        for (int cut = 1; cut <= f + 1; ++cut) {
            double s = 0;
            for (int x = 1; x <= f; ++x) s += (x >= cut || r == 0) ? x : value;
            best = max(best, s / f);
        }
        value = best;
    }
    cout << fixed << setprecision(9) << value << "\n";
}
