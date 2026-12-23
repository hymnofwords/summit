// LNG-04.04 Trace: the same division with whole numbers, with its rest, and with decimals.
#include <bits/stdc++.h>
using namespace std;

int main() {
    cout << "| a | b | `a / b` | `a % b` | `1.0 * a / b` | rounded down |\n|---:|---:|---:|---:|---:|---:|\n";
    for (auto [a, b] : vector<pair<int, int>>{{23, 6}, {24, 6}, {5, 6}, {0, 6}, {-23, 6}, {-24, 6}, {-5, 6}})
        cout << "| " << a << " | " << b << " | " << a / b << " | " << a % b << " | " << 1.0 * a / b << " | " << floor(1.0 * a / b) << " |\n";
}
