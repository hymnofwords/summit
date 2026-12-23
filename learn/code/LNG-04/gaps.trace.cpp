// LNG-04.05 Trace: the distance from a number to the next one that can be stored.
#include <bits/stdc++.h>
using namespace std;

string show(double g) {
    ostringstream o;
    if (g >= 1) o << (long long)g; else o << setprecision(2) << g;
    return o.str();
}

int main() {
    cout << "| Near | Next mark of a `float` | Next mark of a `double` |\n|---:|---:|---:|\n";
    for (auto [name, x] : vector<pair<string, double>>{{"1", 1}, {"1,000", 1e3}, {"1,000,000", 1e6}, {"10^9", 1e9}, {"10^12", 1e12}, {"10^15", 1e15}, {"10^16", 1e16}, {"10^18", 1e18}}) {
        float f = float(x);
        cout << "| " << name << " | " << show(double(nextafterf(f, INFINITY)) - double(f)) << " | " << show(nextafter(x, INFINITY) - x) << " |\n";
    }
}
