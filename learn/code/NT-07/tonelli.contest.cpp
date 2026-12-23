#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
// [region snippet]
u64 mulmod(u64 a, u64 b, u64 m) { return (u128)a * b % m; }
u64 powmod(u64 a, u64 e, u64 m) {
    u64 r = 1 % m;
    for (a %= m; e; e >>= 1, a = mulmod(a, a, m))
        if (e & 1) r = mulmod(r, a, m);
    return r;
}
// a square root of a modulo the prime p, or -1; the smaller of the two roots is returned
ll sqrtMod(u64 a, u64 p) {
    a %= p;
    if (a == 0) return 0;
    if (p == 2) return a;
    if (powmod(a, (p - 1) / 2, p) != 1) return -1;              // Euler: not a square
    u64 q = p - 1, s = 0;
    while (q % 2 == 0) q /= 2, ++s;
    u64 z = 2;
    while (powmod(z, (p - 1) / 2, p) != p - 1) ++z;             // any non-square
    u64 m = s, c = powmod(z, q, p), t = powmod(a, q, p), r = powmod(a, (q + 1) / 2, p);
    while (t != 1) {
        u64 i = 0, t2 = t;
        while (t2 != 1) t2 = mulmod(t2, t2, p), ++i;            // order of t is 2^i
        u64 b = c;
        for (u64 j = 0; j + i + 1 < m; ++j) b = mulmod(b, b, p);
        m = i, c = mulmod(b, b, p), t = mulmod(t, c, p), r = mulmod(r, b, p);
    }
    return min(r, p - r);
}
// [endregion]
int main() {
    u64 a, p;
    cin >> a >> p;
    cout << sqrtMod(a, p) << "\n";
}
