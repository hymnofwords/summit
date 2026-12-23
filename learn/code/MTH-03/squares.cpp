// MTH-03.02: sums of i and i squared (and cubes).
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

// [region power-sums]
// 1 + 2 + ... + n, and 1^2 + ... + n^2, and 1^3 + ... + n^3, in closed form.
ll sumI(ll n) { return n % 2 == 0 ? n / 2 * (n + 1) : (n + 1) / 2 * n; }          // halve the even factor first
lll sumI2(ll n) { return (lll)n * (n + 1) * (2 * n + 1) / 6; }                       // the product is always divisible by 6
lll sumI3(ll n) { lll s = sumI(n); return s * s; }
// [endregion]

// [region range-sums]
// Sum of the squares from l to r: difference of two prefix sums.
lll rangeSquares(ll l, ll r) { return sumI2(r) - sumI2(l - 1); }
// [endregion]

// [region naive-overflow]
// The naive 64-bit evaluation: the product n(n+1)(2n+1) is formed before dividing.
// The multiplication runs in unsigned arithmetic so that the wrap-around is well defined;
// with plain long long the same overflow would be undefined behaviour.
ll sumI2Naive(ll n) {
    ll product = (ll)((unsigned long long)n * (n + 1) * (2 * n + 1));
    return product / 6;
}
// Divide early instead: one of n, n+1 is even, and one of n, n+1, 2n+1 is a multiple of 3.
ll sumI2Safe(ll n) {
    ll a = n, b = n + 1, c = 2 * n + 1;
    if (a % 2 == 0) a /= 2; else b /= 2;
    if (a % 3 == 0) a /= 3; else if (b % 3 == 0) b /= 3; else c /= 3;
    return a * b * c;
}
// [endregion]

// [region pair-counts]
// The number of pairs i < j, and of triples i < j < k, among n items.
ll pairsCount(ll n) { return n * (n - 1) / 2; }
ll triplesCount(ll n) { return n * (n - 1) * (n - 2) / 6; }
// [endregion]

string show(lll x) {
    if (x == 0) return "0";
    string s;
    while (x > 0) { s += char('0' + (int)(x % 10)); x /= 10; }
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    cout << "| n | sum of i | sum of i^2 | sum of i^3 | (sum of i)^2 |\n|---:|---:|---:|---:|---:|\n";
    for (ll n : {1LL, 2LL, 3LL, 4LL, 5LL, 10LL, 100LL}) {
        ll s1 = 0, s2 = 0, s3 = 0;
        for (ll i = 1; i <= n; ++i) { s1 += i; s2 += i * i; s3 += i * i * i; }
        assert(s1 == sumI(n) && s2 == sumI2(n) && s3 == sumI3(n));
        cout << "| " << n << " | " << s1 << " | " << s2 << " | " << s3 << " | " << s1 * s1 << " |\n";
    }
    for (ll n = 0; n <= 2000; ++n) {
        ll s1 = 0, s2 = 0;
        for (ll i = 1; i <= n; ++i) { s1 += i; s2 += i * i; }
        assert(sumI(n) == s1 && sumI2(n) == s2);
        assert(sumI2Safe(n) == s2);
    }
    cout << "\nThe closed forms matched the loops for every n up to 2000.\n\n";

    // Find where each version breaks: largest n for which the result fits in a signed 64-bit integer.
    ll fitsLimit = 0, naiveBreaks = 0;
    for (ll n = 1; ; ++n) {
        if (sumI2(n) > (lll)LLONG_MAX) break;
        fitsLimit = n;
    }
    for (ll n = 1; n <= fitsLimit; ++n)
        if ((lll)n * (n + 1) * (2 * n + 1) > (lll)LLONG_MAX) { naiveBreaks = n; break; }
    cout << "| quantity | value |\n|---|---:|\n";
    cout << "| largest n for which the sum of squares fits in long long | " << fitsLimit << " |\n";
    cout << "| first n where n(n+1)(2n+1) overflows long long | " << naiveBreaks << " |\n";
    assert(naiveBreaks > 0 && naiveBreaks < fitsLimit);
    for (ll n : {naiveBreaks, naiveBreaks + 1000, fitsLimit}) assert((lll)sumI2Safe(n) == sumI2(n));
    ll wrong = sumI2Naive(naiveBreaks);
    assert((lll)wrong != sumI2(naiveBreaks));
    cout << "| naive formula at that n | " << wrong << " |\n| correct value | " << show(sumI2(naiveBreaks)) << " |\n\n";

    cout << "| l | r | sum of squares from l to r |\n|---:|---:|---:|\n";
    for (auto [l, r] : vector<pair<ll, ll>>{{1, 3}, {4, 6}, {10, 10}, {1, 2000000}}) {
        lll brute = 0;
        for (ll i = l; i <= r; ++i) brute += (lll)i * i;
        assert(brute == rangeSquares(l, r));
        cout << "| " << l << " | " << r << " | " << show(brute) << " |\n";
    }
    cout << "\n";

    cout << "| n | pairs i < j | triples i < j < k |\n|---:|---:|---:|\n";
    for (ll n : {3LL, 4LL, 5LL, 10LL, 100LL}) {
        ll p = 0, t = 0;
        for (ll i = 0; i < n; ++i)
            for (ll j = i + 1; j < n; ++j) {
                ++p;
                for (ll k = j + 1; k < n; ++k) ++t;
            }
        assert(p == pairsCount(n) && t == triplesCount(n));
        cout << "| " << n << " | " << p << " | " << t << " |\n";
    }
    // A pyramid of n layers, layer i a square of side i.
    cout << "\nA pyramid of layers 1x1, 2x2, ..., 10x10 holds " << show(sumI2(10)) << " blocks.\n";
}
