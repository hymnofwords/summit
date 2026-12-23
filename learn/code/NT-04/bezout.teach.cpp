// Extended Euclid. Input: a b (both at least 1).
// Output: g = gcd(a, b), then the pair (x, y) with a*x + b*y = g and 0 <= x < b/g.
#include <iostream>
using namespace std;
// [region solve]
// Returns gcd(a, b) and fills x, y so that a*x + b*y = gcd(a, b).
long long extgcd(long long a, long long b, long long& x, long long& y) {
    if (b == 0) {                 // a*1 + 0*0 = a
        x = 1;
        y = 0;
        return a;
    }
    long long x1, y1;
    long long g = extgcd(b, a % b, x1, y1);   // b*x1 + (a % b)*y1 = g
    x = y1;                                   // replace a % b by a - (a / b)*b
    y = x1 - (a / b) * y1;                    // and collect the terms in a and b
    return g;
}
// [endregion]
int main() {
    long long a, b, x, y;
    cin >> a >> b;
    long long g = extgcd(a, b, x, y);
    long long step = b / g;
    x %= step;
    if (x < 0) x += step;
    y = (g - a * x) / b;
    cout << g << ' ' << x << ' ' << y << "\n";
}
