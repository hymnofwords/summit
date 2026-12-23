// Snippets for NT-02 (sieves, factorisation, divisor functions). Every region is shown in an article; main() checks them against plain loops.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region sieve-bits]
// Memory: one bit per odd number, 2 is handled by hand. For n = 10^8 that is about 6 MB instead of 100 MB.
struct OddSieve {
    int n;
    vector<bool> crossed;                                    // crossed[i] stands for the odd number 2*i + 1
    explicit OddSieve(int n_) : n(n_), crossed(n_ / 2 + 1, false) {
        for (ll p = 3; p * p <= n; p += 2)
            if (!crossed[p / 2])
                for (ll m = p * p; m <= n; m += 2 * p) crossed[m / 2] = true;
    }
    bool isPrime(int x) const {
        if (x < 2) return false;
        if (x % 2 == 0) return x == 2;
        return !crossed[x / 2];
    }
};
// [endregion]

// [region segmented]
// Primes in [lo, hi] when hi is huge but hi - lo is small: cross out multiples of the primes up to sqrt(hi) inside the window only.
vector<ll> primesInRange(ll lo, ll hi) {
    ll root = 1;
    while ((root + 1) * (root + 1) <= hi) ++root;
    vector<char> small(root + 1, 1);
    vector<ll> window;
    vector<char> isPrime(hi - lo + 1, 1);
    for (ll p = 2; p <= root; ++p) {
        if (!small[p]) continue;
        for (ll m = p * p; m <= root; m += p) small[m] = 0;
        ll first = max(p * p, (lo + p - 1) / p * p);          // the first multiple of p inside the window, but never p itself
        for (ll m = first; m <= hi; m += p) isPrime[m - lo] = 0;
    }
    for (ll x = max(lo, 2LL); x <= hi; ++x)
        if (isPrime[x - lo]) window.push_back(x);
    return window;
}
// [endregion]

// [region divisor-formulas]
// From a factorisation {(p1, e1), (p2, e2), ...}: the number of divisors is the product of (e + 1);
// their sum is the product of (1 + p + ... + p^e).
ll divisorCount(const vector<pair<ll, int>>& f) {
    ll d = 1;
    for (auto [p, e] : f) d *= e + 1;
    return d;
}
ll divisorSum(const vector<pair<ll, int>>& f) {
    ll s = 1;
    for (auto [p, e] : f) {
        ll term = 1, power = 1;
        for (int i = 0; i < e; ++i) { power *= p; term += power; }
        s *= term;
    }
    return s;
}
// [endregion]

// [region gcd-lcm]
// Euclid's algorithm, and a least common multiple that divides first so the intermediate product stays small.
ll gcdOf(ll a, ll b) {
    while (b) { a %= b; swap(a, b); }
    return a;
}
ll lcmOf(ll a, ll b) { return a / gcdOf(a, b) * b; }
// [endregion]

// [region gcd-array]
// The gcd of a whole array, and the gcd of the differences (the largest m for which all elements agree modulo m).
ll gcdOfArray(const vector<ll>& a) {
    ll g = 0;
    for (ll x : a) g = gcdOf(g, x);
    return g;
}
ll gcdOfDifferences(const vector<ll>& a) {
    ll g = 0;
    for (size_t i = 1; i < a.size(); ++i) g = gcdOf(g, llabs(a[i] - a[0]));
    return g;
}
// [endregion]

// [region perfect-square]
// Is x a perfect square? Take the floating-point root, then repair it by one step either way.
bool isPerfectSquare(ll x) {
    if (x < 0) return false;
    ll r = (ll)sqrtl((long double)x);
    while (r * r > x) --r;
    while ((r + 1) * (r + 1) <= x) ++r;
    return r * r == x;
}
// [endregion]

static bool plainPrime(int x) {
    if (x < 2) return false;
    for (int d = 2; d * d <= x; ++d) if (x % d == 0) return false;
    return true;
}

int main() {
    OddSieve s(5000);
    for (int x = 0; x <= 5000; ++x) assert(s.isPrime(x) == plainPrime(x));
    for (ll lo : {1LL, 2LL, 90LL, 1000LL, 999900LL})
        for (ll width : {0LL, 5LL, 300LL}) {
            vector<ll> got = primesInRange(lo, lo + width), want;
            for (ll x = lo; x <= lo + width; ++x) if (x >= 2 && plainPrime((int)x)) want.push_back(x);
            assert(got == want);
        }
    assert(divisorCount({{2, 2}, {3, 1}}) == 6 && divisorSum({{2, 2}, {3, 1}}) == 28);
    assert(divisorCount({{2, 3}, {3, 2}, {5, 1}}) == 24 && divisorSum({{2, 3}, {3, 2}, {5, 1}}) == 1170);
    for (ll a = 0; a <= 60; ++a)
        for (ll b = 0; b <= 60; ++b) assert(gcdOf(a, b) == std::gcd(a, b));
    assert(lcmOf(4, 6) == 12 && lcmOf(1000000007LL, 998244353LL) == 1000000007LL * 998244353LL);
    assert(gcdOfArray({12, 18, 30}) == 6 && gcdOfDifferences({17, 35, 53, 89}) == 18 && gcdOfDifferences({4, 4}) == 0);
    for (ll x = 0; x <= 1000; ++x) { ll r = 0; while (r * r < x) ++r; assert(isPerfectSquare(x) == (r * r == x)); }
    assert(isPerfectSquare(999999999999999999LL) == false && isPerfectSquare(1000000000000000000LL) == true);
    puts("snippets ok");
}
