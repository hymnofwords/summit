#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b;
    while (cin >> a >> b) {
        long long best = max(a, b);                  // gcd(a, 0) = a
        if (a != 0 && b != 0) { best = 1; for (long long d = 1; d <= min(a, b); ++d) if (a % d == 0 && b % d == 0) best = d; }
        cout << best << "\n";
    }
}
