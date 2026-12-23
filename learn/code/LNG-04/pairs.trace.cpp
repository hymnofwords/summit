// LNG-04.06 Trace: pairs that are equal on paper.
#include <bits/stdc++.h>
using namespace std;

void row(const string& a, const string& b, double x, double y) {
    cout << "| `" << a << "` | `" << b << "` | " << (x == y ? "true" : "false") << " | " << setprecision(2) << fabs(x - y) << " |\n";
}

int main() {
    cout << "| Left side | Right side | `==` | Difference |\n|---|---|---|---:|\n";
    row("0.1 + 0.2", "0.3", 0.1 + 0.2, 0.3);
    row("0.25 + 0.5", "0.75", 0.25 + 0.5, 0.75);
    row("3 * 1.1", "3.3", 3 * 1.1, 3.3);
    row("(0.1 + 0.2) + 0.3", "0.1 + (0.2 + 0.3)", (0.1 + 0.2) + 0.3, 0.1 + (0.2 + 0.3));
    row("sqrt(2) * sqrt(2)", "2", sqrt(2.0) * sqrt(2.0), 2);
}
