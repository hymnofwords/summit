#include <iostream>
using namespace std;
int main() {
    long long a, b, c, n = 0, first = -1;
    cin >> a >> b >> c;
    for (long long x = 0; a * x <= c; ++x)
        if ((c - a * x) % b == 0) { if (first < 0) first = x; ++n; }
    cout << n << ' ' << first << "\n";
}
