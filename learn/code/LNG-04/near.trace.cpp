// LNG-04.06 Trace: a fixed tolerance against one that grows with the numbers.
#include <bits/stdc++.h>
using namespace std;

// [region near]
bool same(double a, double b) {
    return abs(a - b) <= 1e-9 * max({1.0, abs(a), abs(b)});
}
// [endregion]

int main() {
    cout << "| a | b | `a == b` | `abs(a - b) < 1e-9` | `same(a, b)` |\n|---|---|---|---|---|\n";
    auto row = [](const string& na, const string& nb, double a, double b) {
        auto yes = [](bool v) { return v ? "yes" : "no"; };
        cout << "| " << na << " | " << nb << " | " << yes(a == b) << " | " << yes(abs(a - b) < 1e-9) << " | " << yes(same(a, b)) << " |\n";
    };
    double s = 0; for (int i = 0; i < 1'000'000; i++) s += 1000.1;
    row("0.1 + 0.2", "0.3", 0.1 + 0.2, 0.3);
    row("1000.1 added a million times", "1,000,100,000", s, 1000100000.0);
    row("2.0", "2.001", 2.0, 2.001);
    row("10^−12", "2·10^−12", 1e-12, 2e-12);
}
