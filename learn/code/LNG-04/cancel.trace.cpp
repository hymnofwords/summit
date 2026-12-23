// LNG-04.05 Trace: the difference of two nearly equal roots, directly and rewritten.
#include <bits/stdc++.h>
using namespace std;

int main() {
    cout << "| x | `sqrt(x + 1) - sqrt(x)` | `1 / (sqrt(x + 1) + sqrt(x))` |\n|---:|---:|---:|\n";
    for (auto [name, x] : vector<pair<string, double>>{{"100", 1e2}, {"10^8", 1e8}, {"10^12", 1e12}, {"10^15", 1e15}, {"10^16", 1e16}})
        cout << "| " << name << " | " << setprecision(10) << sqrt(x + 1) - sqrt(x) << " | " << 1 / (sqrt(x + 1) + sqrt(x)) << " |\n";
}
