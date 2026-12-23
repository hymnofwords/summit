#include <iostream>
using namespace std;
int main() {
    long long a, b, m;
    cin >> a >> b >> m;
    // [region snippet]
    long long r0 = a, r1 = m, s0 = 1, s1 = 0;
    while (r1) { long long q = r0 / r1; r0 -= q * r1; swap(r0, r1); s0 -= q * s1; swap(s0, s1); }
    long long g = r0, count = 0, x = -1;               // g = gcd(a, m), a*s0 = g (mod m)
    if (b % g == 0) {
        long long step = m / g;
        count = g;
        x = (long long)((__int128)((s0 % step + step) % step) * (b / g) % step);
    }
    // [endregion]
    cout << count << ' ' << x << "\n";
}
