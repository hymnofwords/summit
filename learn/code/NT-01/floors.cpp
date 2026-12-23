// NT-01.02: floor and ceiling with integers.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region floor-ceil]
// Floor and ceiling of a / b for any a and any b > 0. C++ rounds a / b towards zero, so negative a needs a fix.
ll floorDiv(ll a, ll b) {
    ll q = a / b;
    if (a % b != 0 && a < 0) --q;        // truncation went up; step back down
    return q;
}
ll ceilDiv(ll a, ll b) { return a / b + (a % b > 0); }
// [endregion]

// [region floor-mod]
// The remainder that always lands in 0..b-1, so that a == floorDiv(a, b) * b + floorMod(a, b).
ll floorMod(ll a, ll b) { ll r = a % b; return r < 0 ? r + b : r; }
// [endregion]

// [region ceil-positive]
// For a >= 0 and b > 0 the usual form is (a + b - 1) / b. It can overflow when a is near the limit of ll.
ll ceilPositive(ll a, ll b) { return (a + b - 1) / b; }
// This form cannot overflow: one extra step exactly when there is a remainder.
ll ceilSafe(ll a, ll b) { return a / b + (a % b != 0); }
// [endregion]

// [region count-multiples]
// How many multiples of d lie in l..r, for 1 <= l <= r and d >= 1.
ll multiplesIn(ll l, ll r, ll d) { return r / d - (l - 1) / d; }
// Requires a >= 0, d > 0, and the rounded multiple to fit in ll.
ll roundUp(ll a, ll d) { return ceilSafe(a, d) * d; }
// [endregion]

// [region isqrt]
// Largest r with r * r <= n, without trusting floating point near the edges.
ll isqrt(ll n) {
    ll r = (ll)sqrtl((long double)n);
    while (r > 0 && r > n / r) --r;
    while (r + 1 <= n / (r + 1)) ++r;
    return r;
}
// [endregion]

// [region quotient-blocks]
// Sum of floor(n / i) for i = 1..n, here 1 <= n <= 10^12. Many consecutive i give the same quotient, so jump over each block.
ll sumOfQuotients(ll n) {
    ll total = 0;
    for (ll i = 1; i <= n;) {
        ll q = n / i;
        ll last = n / q;                 // the largest i that still gives the same quotient q
        total += q * (last - i + 1);
        i = last + 1;
    }
    return total;
}
// How many different values floor(n / i) takes.
int distinctQuotients(ll n) {
    int count = 0;
    for (ll i = 1; i <= n; i = n / (n / i) + 1) ++count;
    return count;
}
// [endregion]

int main() {
    assert(ceilDiv(LLONG_MIN, 1) == LLONG_MIN);
    assert(ceilDiv(LLONG_MIN, LLONG_MAX) == -1);
    assert(floorMod(LLONG_MAX - 1, LLONG_MAX) == LLONG_MAX - 1);
    assert(floorMod(LLONG_MIN, LLONG_MAX) == LLONG_MAX - 1);
    assert(isqrt(0) == 0 && isqrt(LLONG_MAX) == 3037000499LL);
    cout << "Division by 3, with a from -7 to 7.\n\n| a | a / 3 in C++ | a % 3 in C++ | floor | floor mod | ceil |\n|---:|---:|---:|---:|---:|---:|\n";
    for (int a = -7; a <= 7; ++a) {
        ll fl = floorDiv(a, 3), ce = ceilDiv(a, 3), fm = floorMod(a, 3);
        // the reference answers come from the real-number quotient
        assert(fl == (ll)floor((double)a / 3) && ce == (ll)ceil((double)a / 3));
        assert(a == fl * 3 + fm && 0 <= fm && fm < 3);
        cout << "| " << a << " | " << a / 3 << " | " << a % 3 << " | " << fl << " | " << fm << " | " << ce << " |\n";
    }
    for (ll a = 0; a <= 200; ++a)
        for (ll b = 1; b <= 30; ++b) {
            assert(ceilPositive(a, b) == ceilSafe(a, b));
            assert(ceilSafe(a, b) == ceilDiv(a, b));
            ll hi = max<ll>(a, 1), counted = 0;
            for (ll x = 1; x <= hi; ++x) counted += x % b == 0;
            assert(multiplesIn(1, hi, b) == counted);
        }
    cout << "\nceil(a / b) equals (a + b - 1) / b for every a in 0..200 and b in 1..30.\n\n";

    ll big = LLONG_MAX - 5;
    assert(ceilSafe(big, 10) == big / 10 + 1);
    cout << "Near the top of long long: a = " << big << ", b = 10\n\n| form | value |\n|---|---:|\n";
    cout << "| a / 10 + (a % 10 != 0) | " << ceilSafe(big, 10) << " |\n";
    cout << "| (a + 9) / 10 would need a + 9 = " << (unsigned long long)big + 9 << " | more than the largest long long |\n\n";

    assert(multiplesIn(1, 100, 7) == 14 && multiplesIn(15, 100, 7) == 12 && multiplesIn(8, 13, 7) == 0);
    assert(roundUp(0, 8) == 0 && roundUp(1, 8) == 8 && roundUp(16, 8) == 16 && roundUp(17, 8) == 24);
    for (ll n : {0LL, 1LL, 2LL, 3LL, 4LL, 15LL, 16LL, 17LL, 999999999999LL, 1000000000000LL, (1LL << 62)}) {
        ll r = isqrt(n);
        assert(r * r <= n && (r + 1) * (r + 1) > n);
    }
    cout << "Floor of a square root, checked on small and very large n.\n\n";

    mt19937 rng(11);
    for (int t = 0; t < 300; ++t) {
        ll n = 1 + rng() % 3000, a = 1 + rng() % 12, b = 1 + rng() % 12;
        assert(n / a / b == n / (a * b));                              // floor of a floor
        ll brute = 0;
        for (ll i = 1; i <= n; ++i) brute += n / i;
        assert(sumOfQuotients(n) == brute);
    }
    cout << "| n | sum of floor(n / i) | blocks needed | 2 * sqrt(n) |\n|---:|---:|---:|---:|\n";
    for (ll n : {10LL, 100LL, 10000LL, 1000000LL}) {
        int d = distinctQuotients(n);
        assert(d <= 2 * isqrt(n));
        cout << "| " << n << " | " << sumOfQuotients(n) << " | " << d << " | " << 2 * isqrt(n) << " |\n";
    }
    cout << "\nThe block jump matched the plain loop on 300 random n, and nested floors agreed: floor(floor(n / a) / b) == floor(n / (a * b)).\n";
}
