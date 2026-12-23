// LNG-03.07 Table: the same numbers under each setting.
#include <bits/stdc++.h>
using namespace std;

int main() {
    cout << "| The number in the code | Nothing set | `setprecision(3)` | `setprecision(10)` | `fixed << setprecision(3)` | `scientific << setprecision(3)` |\n|---|---:|---:|---:|---:|---:|\n";
    const vector<pair<string, double>> v = {
        {"2.0 / 3", 2.0 / 3}, {"1234.5678", 1234.5678}, {"1234567.891", 1234567.891},
        {"0.00012345", 0.00012345}, {"5.0", 5.0}, {"99.9996", 99.9996}};
    for (auto& [name, x] : v) {
        ostringstream a, b, c, d, e;
        a << x; b << setprecision(3) << x; c << setprecision(10) << x;
        d << fixed << setprecision(3) << x; e << scientific << setprecision(3) << x;
        cout << "| `" << name << "` | " << a.str() << " | " << b.str() << " | " << c.str() << " | " << d.str() << " | " << e.str() << " |\n";
    }
}
