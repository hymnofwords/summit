// LNG-04.06 Trace: add 0.1 and ask after every step whether 1 is reached.
#include <bits/stdc++.h>
using namespace std;

int main() {
    cout << "| Step | `cout << x` | x with 20 places | `x == 1.0` |\n|---:|---:|---|---|\n";
    double x = 0;
    for (int step = 1; step <= 11; step++) {
        x += 0.1;
        if (step < 8 && step != 3) continue;
        cout << "| " << step << " | " << x << " | " << format("{:.20f}", x) << " | " << (x == 1.0 ? "true" : "false") << " |\n";
    }
}
