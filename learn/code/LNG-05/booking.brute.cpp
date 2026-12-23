// LNG-05.07 Check: looks for a common unit of time; for large values compares the common part.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        long long a, b, c, d; cin >> a >> b >> c >> d;
        bool hit = false;
        if (max(b, d) <= 1000) { for (long long x = 0; x < 1000; x++) hit |= x >= a && x < b && x >= c && x < d; }
        else hit = min(b, d) - max(a, c) > 0;
        cout << (hit ? "COLLISION" : "OK") << "\n";
    }
}
