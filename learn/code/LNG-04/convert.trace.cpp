// LNG-04.04 Trace: five ways from a decimal to a whole number.
#include <bits/stdc++.h>
using namespace std;

int main() {
    cout << "| x | `(int)x` | `floor(x)` | `ceil(x)` | `round(x)` | `llround(x)` |\n|---:|---:|---:|---:|---:|---:|\n";
    for (double x : {2.3, 2.5, 2.7, 3.0, -2.3, -2.5, -2.7})
        cout << "| " << x << " | " << (int)x << " | " << floor(x) << " | " << ceil(x) << " | " << round(x) << " | " << llround(x) << " |\n";
}
