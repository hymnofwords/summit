#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// returns gcd(a, b) and x, y with a*x + b*y = gcd
long long ext(long long a, long long b, long long& x, long long& y) {
    if (!b) { x = 1; y = 0; return a; }
    long long x1, y1, g = ext(b, a % b, x1, y1);
    x = y1;
    y = x1 - a / b * y1;
    return g;
}
// merge x = r (mod m) with x = s (mod n); false if they contradict
bool merge(long long& r, long long& m, long long s, long long n) {
    long long p, q, g = ext(m, n, p, q);
    if ((s - r) % g) return false;
    long long step = n / g;
    long long k = (long long)((__int128)((s - r) / g % step) * p % step);
    r += m * k;
    m *= step;                                  // the new modulus is lcm(m, n)
    r = ((r % m) + m) % m;
    return true;
}
// [endregion]
int main() {
    int k;
    cin >> k;
    long long r = 0, m = 1;
    bool ok = true;
    while (k--) {
        long long s, n;
        cin >> s >> n;
        if (ok) ok = merge(r, m, s % n, n);
    }
    if (ok) cout << r << " " << m << "\n";
    else cout << -1 << "\n";
}
