// LNG-04.03 Trace: three ways to the middle of two large numbers.
#include <bits/stdc++.h>
using namespace std;

int main() {
    cout << "| left | right | `(left + right) / 2` | `left + (right - left) / 2` | `midpoint(left, right)` |\n|---:|---:|---:|---:|---:|\n";
    for (auto [l, r] : vector<pair<int, int>>{{10, 20}, {10, 21}, {1'500'000'000, 1'700'000'000}})
        cout << "| " << l << " | " << r << " | " << int(unsigned(l) + unsigned(r)) / 2 << " | " << l + (r - l) / 2 << " | " << midpoint(l, r) << " |\n";
}
