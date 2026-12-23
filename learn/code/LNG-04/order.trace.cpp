// LNG-04.04 Trace: five ways to write "45 of 60 in percent".
#include <bits/stdc++.h>
using namespace std;

int main() {
    int done = 45, total = 60;
    cout << "| Expression | First step | Result |\n|---|---|---:|\n";
    cout << "| `done / total * 100` | 45 / 60 = " << done / total << " | " << done / total * 100 << " |\n";
    cout << "| `done * 100 / total` | 45 · 100 = " << done * 100 << " | " << done * 100 / total << " |\n";
    cout << "| `100.0 * done / total` | 100.0 · 45 = " << 100.0 * done << ", a decimal | " << 100.0 * done / total << " |\n";
    cout << "| `double(done) / total * 100` | 45.0 / 60 = " << double(done) / total << " | " << double(done) / total * 100 << " |\n";
    cout << "| `double(done / total) * 100` | 45 / 60 = " << done / total << ", converted too late | " << double(done / total) * 100 << " |\n";
}
