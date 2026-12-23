// LNG-08.01 Trace: exact iteration counts across the four pair-loop shapes.
#include <bits/stdc++.h>
using namespace std;
int main() {
    cout << "| `n` | All pairs (`j = 0`) | Ordered `i != j` | Unordered + self (`j = i`) | Distinct (`j = i + 1`) |\n";
    cout << "|---:|---:|---:|---:|---:|\n";
    for (int n : {1, 2, 3, 4, 5, 6}) {
        int a = 0, b = 0, c = 0, d = 0;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) a++;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) b++;
        for (int i = 0; i < n; i++) for (int j = i; j < n; j++) c++;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) d++;
        cout << "| " << n << " | " << a << " | " << b << " | " << c << " | " << d << " |\n";
    }
}
