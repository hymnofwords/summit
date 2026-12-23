// LNG-05.03 Trace: how C++ reads expressions without brackets.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int a = 20, b = 2, c = 5;
    cout << "| You write | C++ reads | Value |\n|---|---|---:|\n";
    cout << "| `a + b * c` | `a + (b * c)` | " << a + b * c << " |\n";
    cout << "| `(a + b) * c` | the same | " << (a + b) * c << " |\n";
    cout << "| `a / b * c` | `(a / b) * c` | " << a / b * c << " |\n";
    cout << "| `a / (b * c)` | the same | " << a / (b * c) << " |\n";
    cout << "| `a - b - c` | `(a - b) - c` | " << a - b - c << " |\n";
    cout << "| `a % c + b` | `(a % c) + b` | " << a % c + b << " |\n";
    cout << "| `-a % 3` | `(-a) % 3` | " << -a % 3 << " |\n";
}
