#include <iostream>
using namespace std;
int main() {
    long long a, b, m, n = 0, first = -1;
    cin >> a >> b >> m;
    for (long long x = 0; x < m; ++x)
        if (a * x % m == b) { if (first < 0) first = x; ++n; }
    cout << n << ' ' << first << "\n";
}
