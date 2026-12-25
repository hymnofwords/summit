// Short pieces quoted in NT-01. Each region compiles and is checked by the asserts in main.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region even-sum-pairs]
// Pairs (i < j) whose sum is even: both even or both odd. Count each kind, then choose two.
ll pairsWithEvenSum(const vector<ll>& a) {
    ll even = 0, odd = 0;
    for (ll x : a) (x % 2 == 0 ? even : odd)++;
    return even * (even - 1) / 2 + odd * (odd - 1) / 2;
}
// [endregion]

// [region seconds-split]
// Split a count of seconds into hours, minutes and seconds: one floor and one remainder at each level.
struct Clock { ll h; int m, s; };
Clock splitSeconds(ll total) {
    return {total / 3600, int(total / 60 % 60), int(total % 60)};
}
// [endregion]

// [region index-to-cell]
// Cell number i of a grid with w columns, counting from 0, sits in row i / w and column i % w.
pair<ll, ll> cellOf(ll i, ll w) { return {i / w, i % w}; }
// [endregion]

// [region digits-via-string]
// Digits through a string: shorter to write, a bit slower, handy when the number arrives as text anyway.
int digitSumText(const string& s) {
    int sum = 0;
    for (char c : s)
        if (isdigit((unsigned char)c)) sum += c - '0';
    return sum;
}
// [endregion]

// [region divisible-by-digit-sum]
// A number that can be divided by its own digit sum.
bool divisibleByDigitSum(ll n) {
    ll s = 0;
    for (ll x = n; x > 0; x /= 10) s += x % 10;
    return n % s == 0;
}
// [endregion]

// [region gcd-of-array]
// gcd of a whole list: start from 0, because gcd(0, x) = x.
ll gcdOfArray(const vector<ll>& a) {
    ll g = 0;
    for (ll x : a) g = gcd(g, x);
    return g;
}
// [endregion]

// [region negative-base]
// Digits of any n (also negative) in base b <= -2, most significant first. Digits lie in 0 .. |b| - 1.
vector<int> digitsNegativeBase(ll n, int b) {
    vector<int> d;
    do {
        ll r = n % b;
        n /= b;
        if (r < 0) { r -= b; ++n; }        // move the remainder up into 0 .. |b| - 1
        d.push_back((int)r);
    } while (n != 0);
    reverse(d.begin(), d.end());
    return d;
}
// [endregion]

// [region balanced-ternary]
// Digits -1, 0, 1 of any n with place values 1, 3, 9, 27, ..., most significant first.
vector<int> balancedTernary(ll n) {
    vector<int> d;
    do {
        int r = (int)(((n % 3) + 3) % 3);
        if (r == 2) r = -1;                // 2 = 3 - 1: one more in the next place, minus one here
        d.push_back(r);
        n = (n - r) / 3;
    } while (n != 0);
    reverse(d.begin(), d.end());
    return d;
}
// [endregion]

// [region lcm-with-cap]
// Nonnegative entries and limit. A zero anywhere makes the final lcm zero.
ll lcmOfArray(const vector<ll>& a, ll limit) {
    if (find(a.begin(), a.end(), 0LL) != a.end()) return 0;
    if (limit < 1) return -1;
    ll l = 1;
    for (ll x : a) {
        ll g = gcd(l, x);
        ll part = l / g;
        if (part > limit / x) return -1;
        l = part * x;
    }
    return l;
}
// [endregion]

// [region has-factor-in-range]
// Does positive n have a proper divisor d with 2 <= d <= k and d < n? Only d up to sqrt(n) need testing, because a large divisor has a small partner.
bool hasDivisorUpTo(ll n, ll k) {
    for (ll d = 2; d <= k && d <= n / d; ++d)
        if (n % d == 0) return true;
    return false;
}
// [endregion]

int main() {
    assert(pairsWithEvenSum({1, 2, 3, 4, 5}) == 3 + 1);                   // odd: 1,3,5 give 3 pairs; even: 2,4 give 1
    assert(pairsWithEvenSum({}) == 0 && pairsWithEvenSum({7}) == 0 && pairsWithEvenSum({-3, 5}) == 1);
    Clock c = splitSeconds(98765);
    assert(c.h == 27 && c.m == 26 && c.s == 5);
    assert(cellOf(17, 5) == make_pair(3LL, 2LL) && cellOf(0, 5) == make_pair(0LL, 0LL));
    assert(digitSumText("9045") == 18 && digitSumText("a1b2") == 3);
    assert(divisibleByDigitSum(18) && divisibleByDigitSum(12) && !divisibleByDigitSum(13));
    assert(gcdOfArray({12, 18, 30}) == 6 && gcdOfArray({}) == 0 && gcdOfArray({0, 0, 9}) == 9);
    assert(lcmOfArray({4, 6, 0}, 5) == 0 && lcmOfArray({0, 0}, 1) == 0);
    assert(lcmOfArray({4, 6, 10}, 1000) == 60 && lcmOfArray({4, 6, 10}, 50) == -1);
    assert(hasDivisorUpTo(91, 7) && !hasDivisorUpTo(91, 6) && !hasDivisorUpTo(97, 100) && hasDivisorUpTo(100, 2) && !hasDivisorUpTo(101, 1000));
    assert(digitsNegativeBase(6, -2) == (vector<int>{1, 1, 0, 1, 0}) && digitsNegativeBase(-3, -2) == (vector<int>{1, 1, 0, 1}));
    assert(digitsNegativeBase(0, -2) == vector<int>{0} && digitsNegativeBase(7, -2) == (vector<int>{1, 1, 0, 1, 1}));
    assert(balancedTernary(5) == (vector<int>{1, -1, -1}) && balancedTernary(-5) == (vector<int>{-1, 1, 1}) && balancedTernary(0) == vector<int>{0});
    for (ll n = -3000; n <= 3000; ++n) {
        for (int b : {-2, -3, -10}) {
            ll back = 0;
            for (int x : digitsNegativeBase(n, b)) { assert(0 <= x && x < -b); back = back * b + x; }
            assert(back == n);
        }
        ll back = 0;
        for (int x : balancedTernary(n)) { assert(-1 <= x && x <= 1); back = back * 3 + x; }
        assert(back == n);
    }
    cout << "snippets ok\n";
}
