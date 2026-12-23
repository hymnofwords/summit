// LNG-05.04 Trace: buses with 4 seats for 0 to 9 children.
#include <bits/stdc++.h>
using namespace std;

int main() {
    cout << "| Children n | `n / 4`, full buses | `n + 3` | `(n + 3) / 4`, buses needed |\n|---:|---:|---:|---:|\n";
    for (int n : {0, 1, 3, 4, 5, 7, 8, 9}) cout << "| " << n << " | " << n / 4 << " | " << n + 3 << " | " << (n + 3) / 4 << " |\n";
}
