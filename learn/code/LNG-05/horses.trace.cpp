// LNG-05.02 Trace: position after i steps on a carousel with 5 horses.
#include <bits/stdc++.h>
using namespace std;

int main() {
    cout << "| Steps i | Horses passed, full rounds | `i % 5` | Horse number `i % 5 + 1` |\n|---:|---:|---:|---:|\n";
    for (int i : {0, 1, 4, 5, 6, 13, 1000}) cout << "| " << i << " | " << i / 5 << " | " << i % 5 << " | " << i % 5 + 1 << " |\n";
}
