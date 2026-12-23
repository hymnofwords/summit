#include <bits/stdc++.h>
using namespace std;
int main() {
    long long x1, y1, x2, y2;
    cin >> x1 >> y1 >> x2 >> y2;
    // search the smallest coefficients that fit both points, with the sign rule
    for (long long a = 0; a <= 20; ++a)
        for (long long b = -20; b <= 20; ++b) {
            if ((a == 0 && b <= 0)) continue;
            long long c = -(a * x1 + b * y1);
            if (a * x2 + b * y2 + c == 0 && gcd(gcd(a, b), c) == 1) { cout << a << " " << b << " " << c << "\n"; return 0; }
        }
}
