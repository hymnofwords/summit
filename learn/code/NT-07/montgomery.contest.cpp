#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
// [region snippet]
// multiplication modulo an odd m < 2^62 without any division
struct Montgomery {
    u64 m, inv, r2;
    explicit Montgomery(u64 mod) : m(mod), inv(1) {
        for (int i = 0; i < 6; ++i) inv *= 2 - m * inv;         // Newton: m * inv = 1 mod 2^64
        r2 = -(u128)m % m;                                      // 2^128 mod m
    }
    u64 reduce(u128 x) const {                                  // x * 2^-64 mod m, for x < m * 2^64
        u64 q = (u64)x * inv;
        u64 high = x >> 64, sub = (u128)q * m >> 64;
        return high >= sub ? high - sub : high + m - sub;
    }
    u64 to(u64 a) const { return reduce((u128)(a % m) * r2); }
    u64 mul(u64 a, u64 b) const { return reduce((u128)a * b); }
    u64 from(u64 a) const { return reduce(a); }
};
u64 product(const vector<u64>& v, u64 m) {
    Montgomery mg(m);
    u64 r = mg.to(1);
    for (u64 x : v) r = mg.mul(r, mg.to(x));
    return mg.from(r);
}
// [endregion]
int main() {
    int n;
    u64 m;
    cin >> n >> m;
    vector<u64> v(n);
    for (u64& x : v) cin >> x;
    cout << product(v, m) << "\n";
}
