// roots: q queries, each a number x (0 <= x <= 10^18). Print floor(sqrt(x)) and floor(cbrt(x)) on one line.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region solve]
// The largest v in [lo, hi] with ok(v) true. Needs ok(lo) true and ok monotone: true, true, ..., false, false.
template <integral T, invocable<T> Pred>
T lastTrue(T lo, T hi, Pred ok) {
    while (lo < hi) {
        T mid = lo + (hi - lo + 1) / 2;                // round up so the loop always makes progress
        if (ok(mid)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

ll isqrt(ll x) { return lastTrue<ll>(0, 1000000000, [&](ll m) { return m == 0 || m <= x / m; }); }       // m*m <= x without overflow
ll icbrt(ll x) { return lastTrue<ll>(0, 1000000, [&](ll m) { return m * m * m <= x; }); }               // 10^6 cubed still fits in ll
// [endregion]

int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ll x;
        scanf("%lld", &x);
        printf("%lld %lld\n", isqrt(x), icbrt(x));
    }
}
