// MTH-03.01: arithmetic and geometric series, and where they show up in running times.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

// [region arithmetic-sum]
// First term a, common difference d, n terms: a + (a + d) + ... + (a + (n - 1) d).
// Pair the first with the last: n / 2 pairs, each worth 2a + (n - 1)d. Multiply, then halve.
lll arithmeticSum(ll a, ll d, ll n) {
    return (lll)n * (2 * (lll)a + (lll)(n - 1) * d) / 2;     // n * (2a + (n-1)d) is always even
}
// [endregion]

// [region geometric-sum]
// 1 + r + r^2 + ... + r^(n-1) for r != 1 is (r^n - 1) / (r - 1). Exact, for small cases.
lll geometricSum(ll r, int n) {
    lll power = 1;
    for (int i = 0; i < n; ++i) power *= r;
    return (power - 1) / (r - 1);
}
// [endregion]

// [region geometric-mod]
// The same sum modulo any m, even when r - 1 has no inverse. Split the sum in halves:
// S(2k) = S(k) * (1 + r^k)  and  S(2k + 1) = 1 + r * S(2k).
struct Pair { ll sum, power; };                // sum = 1 + r + ... + r^(n-1), power = r^n, both mod m
Pair geometricMod(ll r, ll n, ll m) {
    if (n == 0) return {0, 1 % m};
    if (n % 2 == 1) {
        Pair p = geometricMod(r, n - 1, m);
        return {(ll)((1 + (lll)r * p.sum) % m), (ll)((lll)p.power * r % m)};
    }
    Pair h = geometricMod(r, n / 2, m);
    return {(ll)((lll)h.sum * (1 + h.power) % m), (ll)((lll)h.power * h.power % m)};
}
// [endregion]

// [region halving-cost]
// A loop that keeps halving its size does n + n/2 + n/4 + ... units of work in total.
ll halvingWork(ll n) {
    ll work = 0;
    for (; n >= 1; n /= 2) work += n;
    return work;
}
// [endregion]

string show(lll x) {
    if (x == 0) return "0";
    bool neg = x < 0;
    if (neg) x = -x;
    string s;
    while (x > 0) { s += char('0' + (int)(x % 10)); x /= 10; }
    if (neg) s += '-';
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    cout << "| a | d | n | terms | sum by loop | sum by formula |\n|---:|---:|---:|---|---:|---:|\n";
    for (auto [a, d, n] : vector<tuple<ll, ll, ll>>{{3, 4, 5}, {1, 1, 100}, {10, 0, 7}, {7, 3, 1}, {5, 2, 10}}) {
        lll loop = 0;
        string terms;
        for (ll i = 0; i < n; ++i) {
            loop += a + i * d;
            if (i < 5) terms += (i ? ", " : "") + to_string(a + i * d);
        }
        if (n > 5) terms += ", ...";
        assert(loop == arithmeticSum(a, d, n));
        cout << "| " << a << " | " << d << " | " << n << " | " << terms << " | " << show(loop) << " | " << show(arithmeticSum(a, d, n)) << " |\n";
    }
    mt19937_64 rng(4);
    for (int t = 0; t < 500; ++t) {
        ll a = rng() % 1000, d = rng() % 1000, n = rng() % 200;
        lll loop = 0;
        for (ll i = 0; i < n; ++i) loop += a + i * d;
        assert(loop == arithmeticSum(a, d, n));
    }
    assert(arithmeticSum(1, 1, 1000000000LL) == (lll)1000000000LL * 1000000001LL / 2);
    cout << "\nThe formula matched the loop on 500 random series. For a = d = 1 and n = 10^9 it gives "
         << show(arithmeticSum(1, 1, 1000000000LL)) << ".\n\n";

    cout << "| r | n | terms | sum by loop | sum by formula |\n|---:|---:|---|---:|---:|\n";
    for (auto [r, n] : vector<pair<ll, int>>{{2, 10}, {3, 5}, {10, 6}, {-2, 5}}) {
        lll loop = 0, term = 1;
        string terms;
        for (int i = 0; i < n; ++i) {
            loop += term;
            if (i < 5) terms += (i ? ", " : "") + show(term);
            term *= r;
        }
        if (n > 5) terms += ", ...";
        assert(loop == geometricSum(r, n));
        cout << "| " << r << " | " << n << " | " << terms << " | " << show(loop) << " | " << show(geometricSum(r, n)) << " |\n";
    }
    cout << "\n";

    // Modular version, checked against a plain loop.
    for (int t = 0; t < 2000; ++t) {
        ll r = rng() % 50, n = rng() % 60, m = 1 + rng() % 100;
        lll sum = 0, term = 1 % m;
        for (ll i = 0; i < n; ++i) { sum = (sum + term) % m; term = term * r % m; }
        assert(geometricMod(r, n, m).sum == (ll)sum);
    }
    Pair big = geometricMod(2, 1000000000000000000LL, 1000000007LL);
    cout << "1 + 2 + 4 + ... with 10^18 terms, modulo 1000000007: " << big.sum << " (2^n is " << big.power << ")\n\n";
    assert((big.power + 1000000007LL - 1) % 1000000007LL == big.sum);     // for r = 2 the sum is 2^n - 1
    Pair composite = geometricMod(10, 1000000000000000000LL, 1000000);
    cout << "Modulo 10^6, where r - 1 = 9 has no inverse: 1 + 10 + 100 + ... gives " << composite.sum << " (the digits 111111).\n\n";
    assert(composite.sum == 111111);

    cout << "| n | work of the halving loop | 2n |\n|---:|---:|---:|\n";
    for (ll n : {1LL, 8LL, 100LL, 1000000LL, 1000000000000LL}) {
        ll w = halvingWork(n);
        assert(w < 2 * n);
        cout << "| " << n << " | " << w << " | " << 2 * n << " |\n";
    }
    cout << "\n";
    double inf = 0, term = 1;
    for (int i = 0; i < 60; ++i) { inf += term; term /= 2; }
    cout << "1 + 1/2 + 1/4 + ... after 60 terms: " << fixed << setprecision(12) << inf << " (limit 2)\n";
    assert(fabs(inf - 2) < 1e-12);
}
