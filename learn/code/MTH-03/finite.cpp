// MTH-03.05: finite calculus: differences, falling powers and summation by parts.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

// [region falling-power]
// x to the k falling: x (x - 1) (x - 2) ... (x - k + 1), with k factors. For k = 0 it is 1.
ll fallingPower(ll x, int k) {
    ll result = 1;
    for (int i = 0; i < k; ++i) result *= x - i;
    return result;
}
// [endregion]

// [region difference-rule]
// The forward difference of f at x is f(x + 1) - f(x). For falling powers it behaves like a derivative:
//   delta(x falling k) = k * (x falling k-1).
ll deltaFalling(ll x, int k) { return fallingPower(x + 1, k) - fallingPower(x, k); }
// [endregion]

// [region sum-falling]
// Adding up a falling power is the reverse step: the sum of x falling k for x = 0 .. n-1
// is (n falling k+1) / (k + 1), like an integral.
ll sumFalling(ll n, int k) { return fallingPower(n, k + 1) / (k + 1); }
// [endregion]

// [region power-by-falling]
// Sum of x^2 for x = 0 .. n-1 through falling powers: x^2 = x falling 2 + x falling 1.
ll sumSquaresBelow(ll n) { return sumFalling(n, 2) + sumFalling(n, 1); }
// Sum of x^3: x^3 = x falling 3 + 3 (x falling 2) + x falling 1.
ll sumCubesBelow(ll n) { return sumFalling(n, 3) + 3 * sumFalling(n, 2) + sumFalling(n, 1); }
// [endregion]

// [region parts-by-hand]
// Summation by parts:  sum_{i<n} u(i) * delta v(i)  =  u(n) v(n) - u(0) v(0) - sum_{i<n} v(i + 1) * delta u(i).
// Example: u(i) = i and v(i) = 2^i, so delta v = 2^i. Then sum of i * 2^i for i < n equals (n - 2) 2^n + 2.
lll sumITimesPow2(int n) { return (lll)(n - 2) * ((lll)1 << n) + 2; }
// [endregion]

// [region harmonic-parts]
// Sum of H(k) for k = 0 .. n-1 by parts, with u = H(k) and v = k: it equals n H(n) - n.
long double harmonicNumber(int n) { long double h = 0; for (int i = 1; i <= n; ++i) h += 1.0L / i; return h; }
long double sumOfHarmonics(int n) { return n * harmonicNumber(n) - n; }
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
    cout << "| x | x falling 3 | delta | 3 * (x falling 2) |\n|---:|---:|---:|---:|\n";
    for (ll x = 0; x <= 7; ++x) {
        assert(deltaFalling(x, 3) == 3 * fallingPower(x, 2));
        cout << "| " << x << " | " << fallingPower(x, 3) << " | " << deltaFalling(x, 3) << " | " << 3 * fallingPower(x, 2) << " |\n";
    }
    for (int k = 1; k <= 6; ++k)
        for (ll x = -10; x <= 30; ++x) assert(deltaFalling(x, k) == k * fallingPower(x, k - 1));
    cout << "\nThe rule delta(x falling k) = k (x falling k-1) held for k up to 6 and x from -10 to 30.\n\n";

    for (int k = 0; k <= 5; ++k)
        for (ll n = 0; n <= 25; ++n) {
            ll direct = 0;
            for (ll x = 0; x < n; ++x) direct += fallingPower(x, k);
            assert(direct == sumFalling(n, k));
        }
    cout << "| n | sum of x^2, x < n | by falling powers | sum of x^3, x < n | by falling powers |\n|---:|---:|---:|---:|---:|\n";
    for (ll n : {1LL, 2LL, 5LL, 10LL, 100LL}) {
        ll s2 = 0, s3 = 0;
        for (ll x = 0; x < n; ++x) { s2 += x * x; s3 += x * x * x; }
        assert(s2 == sumSquaresBelow(n) && s3 == sumCubesBelow(n));
        assert(s2 == (n - 1) * n * (2 * n - 1) / 6);
        cout << "| " << n << " | " << s2 << " | " << sumSquaresBelow(n) << " | " << s3 << " | " << sumCubesBelow(n) << " |\n";
    }
    cout << "\n| n | sum of i * 2^i, i < n | (n - 2) 2^n + 2 |\n|---:|---:|---:|\n";
    for (int n : {1, 2, 3, 4, 10, 40}) {
        lll direct = 0;
        for (int i = 0; i < n; ++i) direct += (lll)i << i;
        assert(direct == sumITimesPow2(n));
        cout << "| " << n << " | " << show(direct) << " | " << show(sumITimesPow2(n)) << " |\n";
    }
    cout << "\n| n | sum of H(k), k < n | n H(n) - n |\n|---:|---:|---:|\n";
    cout << fixed << setprecision(6);
    for (int n : {1, 2, 3, 10, 1000}) {
        long double direct = 0;
        for (int k = 0; k < n; ++k) direct += harmonicNumber(k);
        assert(fabsl(direct - sumOfHarmonics(n)) < 1e-6L);
        cout << "| " << n << " | " << (double)direct << " | " << (double)sumOfHarmonics(n) << " |\n";
    }
    // Check the by-parts identity itself for random u and v.
    mt19937 rng(6);
    for (int t = 0; t < 500; ++t) {
        int n = 1 + rng() % 20;
        vector<ll> u(n + 1), v(n + 1);
        for (int i = 0; i <= n; ++i) { u[i] = (ll)(rng() % 21) - 10; v[i] = (ll)(rng() % 21) - 10; }
        ll left = 0, right = u[n] * v[n] - u[0] * v[0];
        for (int i = 0; i < n; ++i) {
            left += u[i] * (v[i + 1] - v[i]);
            right -= v[i + 1] * (u[i + 1] - u[i]);
        }
        assert(left == right);
    }
    cout << "\nThe summation-by-parts identity held for 500 random pairs of sequences.\n";
}
