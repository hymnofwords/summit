#include <bits/stdc++.h>
#include "golden.hpp"
using namespace std;
int main() {
    int asked = 0;
    cout << "| question | x | cost |\n|---|---|---|\n" << fixed << setprecision(2);
    auto cost = [&](double x) {
        const double v = fabs(x - 10) + 3 * fabs(x - 62) + 2 * fabs(x - 71);
        cout << "| " << ++asked << " | " << x << " | " << v << " |\n";
        return v;
    };
    const auto [x, v] = goldenMinimum(cost, 0, 100, 5);
    cout << "\nBest point seen after " << asked << " questions: x = " << x << ", cost " << v << ".\n\n";

    cout << "| interval width | target width | golden questions | ternary questions |\n|---|---|---|---|\n";
    for (auto [w, e] : vector<pair<double, double>>{{100, 1}, {1e6, 1e-6}, {1e9, 1e-9}}) {
        int golden = 2, ternary = 0;
        for (double left = w * (sqrt(5.0) - 1) / 2; left > e; left *= (sqrt(5.0) - 1) / 2) ++golden;
        for (double left = w; left > e; left *= 2.0 / 3) ternary += 2;
        cout << "| " << defaultfloat << w << " | " << e << " | " << golden << " | " << ternary << " |\n";
    }
    // A flat stretch away from the bottom: falls, is level, falls again, then rises.
    auto shelf = [](double t) { return t < 20 ? 100 - t : t < 70 ? 80.0 : t < 90 ? 80 - 2 * (t - 70) : 40 + 5 * (t - 90); };
    const auto [sx, sv] = goldenMinimum(shelf, 0, 100, 60);
    cout << fixed << setprecision(2) << "\nOn the function with a shelf the search ends at x = " << sx << " with value " << sv
         << ". The true minimum is " << shelf(90) << " at x = 90.00.\n";
}
