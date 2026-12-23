// Solve a*x = b (mod m). Input: a b m (0 <= a, b < m, m >= 1).
// Output: the number of solutions x in [0, m), then the smallest one (or -1).
#include <iostream>
#include <numeric>
using namespace std;
// [region solve]
// Inverse of a modulo m, or -1 when gcd(a, m) is not 1.
long long inverse(long long a, long long m) {
    long long r0 = a % m, r1 = m, s0 = 1, s1 = 0;     // r_i = a*s_i (mod m)
    while (r1 != 0) {
        long long q = r0 / r1;
        r0 -= q * r1; swap(r0, r1);
        s0 -= q * s1; swap(s0, s1);
    }
    if (r0 != 1 && m != 1) return -1;
    return (s0 % m + m) % m;
}

// All solutions of a*x = b (mod m) are first, first + m/g, ..., g of them.
pair<long long, long long> solveLinear(long long a, long long b, long long m) {
    long long g = gcd(a, m);
    if (b % g != 0) return {0, -1};
    long long m2 = m / g;                              // divide the whole congruence by g
    long long x = (long long)((__int128)((b / g) % m2) * inverse(a / g, m2) % m2);
    return {g, x};
}
// [endregion]
int main() {
    long long a, b, m;
    cin >> a >> b >> m;
    auto [count, x] = solveLinear(a, b, m);
    cout << count << ' ' << x << "\n";
}
