// NT-01.05: divisors in O(sqrt n).
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region divisor-list]
// All divisors of n, in increasing order. Each d up to sqrt(n) brings its partner n / d.
vector<ll> divisorsOf(ll n) {
    vector<ll> small, large;
    for (ll d = 1; d * d <= n; ++d) {
        if (n % d != 0) continue;
        small.push_back(d);
        if (d != n / d) large.push_back(n / d);        // a perfect square has one divisor at the centre
    }
    reverse(large.begin(), large.end());
    small.insert(small.end(), large.begin(), large.end());
    return small;
}
// [endregion]

// [region closest-pair]
// Write n = a * b with a <= b and b - a as small as possible: the largest divisor not above sqrt(n).
pair<ll, ll> closestPair(ll n) {
    ll best = 1;
    for (ll d = 1; d * d <= n; ++d)
        if (n % d == 0) best = d;
    return {best, n / best};
}
// [endregion]

// [region largest-at-most]
// The largest divisor of n that is at most k (k >= 1). Check both members of every pair.
ll largestDivisorAtMost(ll n, ll k) {
    ll best = 1;
    for (ll d = 1; d * d <= n; ++d) {
        if (n % d != 0) continue;
        if (d <= k) best = max(best, d);
        if (n / d <= k) best = max(best, n / d);
    }
    return best;
}
// [endregion]

// [region sum-class]
// Sum of the divisors of n smaller than n, computed in one pass over the pairs.
ll properSum(ll n) {
    if (n == 1) return 0;
    ll s = 1;
    for (ll d = 2; d * d <= n; ++d) {
        if (n % d != 0) continue;
        s += d;
        if (d != n / d) s += n / d;
    }
    return s;
}
// [endregion]

// [region lockers]
// n lockers, all shut. On pass k, every k-th locker changes state. Which ones are open at the end?
vector<int> openLockers(int n) {
    vector<bool> open(n + 1, false);
    for (int k = 1; k <= n; ++k)
        for (int i = k; i <= n; i += k) open[i] = !open[i];
    vector<int> result;
    for (int i = 1; i <= n; ++i)
        if (open[i]) result.push_back(i);
    return result;
}
// [endregion]

int main() {
    cout << "Divisors of 360 by pairs.\n\n| d | 360 / d |\n|---:|---:|\n";
    for (ll d = 1; d * d <= 360; ++d)
        if (360 % d == 0) cout << "| " << d << " | " << 360 / d << " |\n";
    vector<ll> d360 = divisorsOf(360);
    cout << "\nIn order: ";
    for (size_t i = 0; i < d360.size(); ++i) cout << (i ? ", " : "") << d360[i];
    cout << " (" << d360.size() << " divisors)\n\n";
    assert(d360.size() == 24 && d360.front() == 1 && d360.back() == 360);
    assert(divisorsOf(36).size() == 9 && divisorsOf(1) == vector<ll>{1} && divisorsOf(13) == (vector<ll>{1, 13}));

    // Check against the plain loop 1..n.
    for (ll n = 1; n <= 3000; ++n) {
        vector<ll> plain;
        for (ll d = 1; d <= n; ++d)
            if (n % d == 0) plain.push_back(d);
        assert(divisorsOf(n) == plain);
        auto [a, b] = closestPair(n);
        assert(a * b == n && a <= b);
        for (ll x = 1; x <= n; ++x)
            if (n % x == 0 && x * x <= n) assert(x <= a);
        for (ll k : {1LL, 2LL, 5LL, 10LL, 100LL, 5000LL}) {
            ll want = 1;
            for (ll x : plain)
                if (x <= k) want = x;
            assert(largestDivisorAtMost(n, k) == want);
        }
        ll proper = 0;
        for (ll x : plain)
            if (x < n) proper += x;
        assert(properSum(n) == proper);
    }
    cout << "divisorsOf, closestPair, largestDivisorAtMost and properSum matched the plain loop for every n up to 3000.\n\n";

    cout << "| n | divisors | odd count? | perfect square? |\n|---:|---:|:---:|:---:|\n";
    for (ll n : {12LL, 16LL, 36LL, 50LL, 49LL, 1LL}) {
        ll cnt = divisorsOf(n).size(), r = llround(sqrt((double)n));
        bool sq = r * r == n;
        assert((cnt % 2 == 1) == sq);
        cout << "| " << n << " | " << cnt << " | " << (cnt % 2 ? "yes" : "no") << " | " << (sq ? "yes" : "no") << " |\n";
    }
    for (ll n = 1; n <= 20000; ++n) {
        ll r = llround(sqrt((double)n));
        assert((divisorsOf(n).size() % 2 == 1) == (r * r == n));
    }
    cout << "\nThe divisor count is odd exactly for perfect squares, for every n up to 20000.\n\n";

    vector<int> open = openLockers(100);
    cout << "Open lockers out of 100: ";
    for (size_t i = 0; i < open.size(); ++i) cout << (i ? " " : "") << open[i];
    cout << "\n\n";
    assert(open.size() == 10);
    for (int i = 0; i < 10; ++i) assert(open[i] == (i + 1) * (i + 1));

    cout << "Perfect numbers (equal to the sum of their smaller divisors) up to 10000: ";
    vector<ll> perfect;
    for (ll n = 2; n <= 10000; ++n)
        if (properSum(n) == n) perfect.push_back(n);
    for (size_t i = 0; i < perfect.size(); ++i) cout << (i ? ", " : "") << perfect[i];
    cout << "\n\n";
    assert(perfect == (vector<ll>{6, 28, 496, 8128}));
    int abundant = 0, deficient = 0;
    for (ll n = 1; n <= 10000; ++n) (properSum(n) > n ? abundant : deficient) += properSum(n) != n;
    cout << "Up to 10000: " << abundant << " abundant, " << deficient << " deficient, " << perfect.size() << " perfect.\n\n";
    assert(abundant + deficient + (int)perfect.size() == 10000);

    cout << "How many loop steps does the pair method need?\n\n| n | steps of d | plain loop 1..n |\n|---:|---:|---:|\n";
    for (ll n : {100LL, 10000LL, 1000000LL, 1000000000000LL}) {
        ll steps = 0;
        for (ll d = 1; d * d <= n; ++d) ++steps;
        cout << "| " << n << " | " << steps << " | " << n << " |\n";
    }
    // Large check: the divisors of 735134400 (1344 of them) and a 10^12 case.
    assert(divisorsOf(735134400).size() == 1344);
    assert(divisorsOf(963761198400LL).size() == 6720);
    cout << "\n735134400 has 1344 divisors and 963761198400 has 6720.\n";
}
