// MTH-03.03: telescoping sums and products.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region fraction]
// An exact fraction p / q in lowest terms, so that sums of fractions can be compared without rounding.
struct Frac {
    ll p, q;
    Frac(ll a = 0, ll b = 1) { ll g = gcd(llabs(a), llabs(b)); if (g == 0) g = 1; p = a / g; q = b / g; if (q < 0) { p = -p; q = -q; } }
    Frac operator+(const Frac& o) const { return Frac(p * o.q + o.p * q, q * o.q); }
    Frac operator*(const Frac& o) const { return Frac(p * o.p, q * o.q); }
    bool operator==(const Frac& o) const { return p == o.p && q == o.q; }
};
// [endregion]

// [region adjacent-differences]
// Add up a[i + 1] - a[i] over the whole list. Every middle value is added once and subtracted once.
ll sumOfDifferences(const vector<ll>& a) {
    ll total = 0;
    for (size_t i = 0; i + 1 < a.size(); ++i) total += a[i + 1] - a[i];
    return total;
}
// [endregion]

// [region range-from-prefix]
// Prefix sums P[i] = a[0] + ... + a[i - 1]. A range sum is a telescoped difference of two prefixes.
vector<ll> prefixSums(const vector<ll>& a) {
    vector<ll> P(a.size() + 1, 0);
    for (size_t i = 0; i < a.size(); ++i) P[i + 1] = P[i] + a[i];
    return P;
}
ll rangeSum(const vector<ll>& P, int l, int r) { return P[r + 1] - P[l]; }   // a[l] + ... + a[r]
// [endregion]

// [region factorial-sum]
// 1*1! + 2*2! + ... + n*n!  =  (n + 1)! - 1, because i * i! = (i + 1)! - i!.
ll factorialSum(int n) {
    ll fact = 1, total = 0;
    for (int i = 1; i <= n; ++i) {
        fact *= i;
        total += i * fact;
    }
    return total;
}
ll factorial(int n) { ll f = 1; for (int i = 2; i <= n; ++i) f *= i; return f; }
// [endregion]

int main() {
    cout << "| n | sum of 1/(i(i+1)) | n / (n + 1) |\n|---:|---|---|\n";
    for (int n : {1, 2, 3, 4, 10, 20}) {
        Frac s;
        for (int i = 1; i <= n; ++i) s = s + Frac(1, (ll)i * (i + 1));
        assert(s == Frac(n, n + 1));
        cout << "| " << n << " | " << s.p << "/" << s.q << " | " << n << "/" << n + 1 << " |\n";
    }
    cout << "\nEach term is 1/i - 1/(i+1), so the sum collapses to 1 - 1/(n+1).\n\n";

    cout << "| n | product of (1 + 1/i) | n + 1 |\n|---:|---|---:|\n";
    for (int n : {1, 2, 3, 5, 10}) {
        Frac pr(1, 1);
        for (int i = 1; i <= n; ++i) pr = pr * Frac(i + 1, i);
        assert(pr == Frac(n + 1, 1));
        cout << "| " << n << " | " << pr.p << "/" << pr.q << " | " << n + 1 << " |\n";
    }
    cout << "\n";

    cout << "| n | sum of i * i! | (n + 1)! - 1 |\n|---:|---:|---:|\n";
    for (int n = 1; n <= 15; ++n) {
        assert(factorialSum(n) == factorial(n + 1) - 1);
        if (n <= 5 || n == 15) cout << "| " << n << " | " << factorialSum(n) << " | " << factorial(n + 1) - 1 << " |\n";
    }
    cout << "\n";

    for (ll n = 1; n <= 300; ++n) {                           // sum of i(i+1) is n(n+1)(n+2)/3
        ll s = 0;
        for (ll i = 1; i <= n; ++i) s += i * (i + 1);
        assert(s == n * (n + 1) * (n + 2) / 3);
    }
    cout << "Sum of i(i+1) equals n(n+1)(n+2)/3 for every n up to 300: use i(i+1) = [i(i+1)(i+2) - (i-1)i(i+1)] / 3.\n\n";

    vector<ll> a = {7, 2, 9, 4, 4, 10};
    cout << "List 7 2 9 4 4 10: sum of neighbour differences = " << sumOfDifferences(a) << " = last - first = " << a.back() - a.front() << "\n";
    assert(sumOfDifferences(a) == a.back() - a.front());
    vector<ll> sorted = a;
    sort(sorted.begin(), sorted.end());
    assert(sumOfDifferences(sorted) == sorted.back() - sorted.front());
    cout << "After sorting, the gaps add up to max - min = " << sorted.back() - sorted.front() << ".\n\n";

    vector<ll> P = prefixSums(a);
    cout << "| l | r | a[l] + ... + a[r] | P[r+1] - P[l] |\n|---:|---:|---:|---:|\n";
    for (auto [l, r] : vector<pair<int, int>>{{0, 5}, {1, 3}, {2, 2}, {4, 5}}) {
        ll direct = 0;
        for (int i = l; i <= r; ++i) direct += a[i];
        assert(direct == rangeSum(P, l, r));
        cout << "| " << l << " | " << r << " | " << direct << " | " << rangeSum(P, l, r) << " |\n";
    }
    mt19937 rng(2);
    for (int t = 0; t < 500; ++t) {
        int n = 1 + rng() % 30;
        vector<ll> b(n);
        for (ll& x : b) x = (ll)(rng() % 100) - 50;
        vector<ll> Q = prefixSums(b);
        int l = rng() % n, r = l + rng() % (n - l);
        ll direct = 0;
        for (int i = l; i <= r; ++i) direct += b[i];
        assert(direct == rangeSum(Q, l, r));
    }
    cout << "\nRange sums from prefix differences matched direct sums on 500 random lists.\n";
}
