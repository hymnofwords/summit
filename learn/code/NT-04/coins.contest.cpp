#include <iostream>
#include <numeric>
using namespace std;
int main() {
    long long a, b, c;
    cin >> a >> b >> c;
    // [region snippet]
    long long g = gcd(a, b), count = 0, first = -1;
    if (c % g == 0) {
        long long A = a / g, B = b / g, C = c / g;
        long long r0 = A, r1 = B, s0 = 1, s1 = 0;            // inverse of A modulo B
        while (r1) { long long q = r0 / r1; r0 -= q * r1; swap(r0, r1); s0 -= q * s1; swap(s0, s1); }
        long long x = (long long)((__int128)((s0 % B + B) % B) * (C % B) % B);
        if ((__int128)A * x <= C) first = x, count = (C - A * x) / B / A + 1;
    }
    // [endregion]
    cout << count << ' ' << first << "\n";
}
