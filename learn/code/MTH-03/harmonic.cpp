// MTH-03.04: harmonic sums and the natural logarithm.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region harmonic-number]
// H(n) = 1 + 1/2 + ... + 1/n. Adding the small terms first keeps the rounding error low.
long double harmonic(ll n) {
    long double h = 0;
    for (ll i = n; i >= 1; --i) h += 1.0L / i;
    return h;
}
// [endregion]

// [region log-bounds]
// The area under 1/x gives the bounds  ln(n + 1) <= H(n) <= 1 + ln(n).
// The sum minus ln(n) settles near the Euler constant 0.5772156649...
const long double EULER = 0.57721566490153286L;
// [endregion]

// [region sieve-steps]
// Steps made by the loop "for each d, visit every multiple of d up to n".
ll sieveSteps(ll n) {
    ll steps = 0;
    for (ll d = 1; d <= n; ++d)
        for (ll m = d; m <= n; m += d) ++steps;
    return steps;
}
// The same count without running the loop: each d makes floor(n / d) visits.
ll sieveStepsByFloors(ll n) {
    ll steps = 0;
    for (ll d = 1; d <= n; ++d) steps += n / d;
    return steps;
}
// [endregion]

// [region book-stack]
// Stack books of length 1 over the edge of a table. The k-th book from the top can stick out
// 1 / (2k) beyond the one below it, so n books reach H(n) / 2. How many books reach a given overhang?
int booksForOverhang(int length) {
    long double reach = 0;
    int n = 0;
    while (reach < length) {
        ++n;
        reach += 0.5L / n;
    }
    return n;
}
// [endregion]

int main() {
    cout << "| n | H(n) | ln n | H(n) - ln n |\n|---:|---:|---:|---:|\n";
    cout << fixed << setprecision(6);
    for (ll n : {1LL, 2LL, 10LL, 100LL, 1000LL, 1000000LL, 100000000LL}) {
        long double h = harmonic(n), l = logl((long double)n);
        assert(h >= logl((long double)n + 1) - 1e-12L && h <= 1 + l + 1e-12L);
        cout << "| " << n << " | " << (double)h << " | " << (double)l << " | " << (double)(h - l) << " |\n";
    }
    assert(fabsl(harmonic(100000000LL) - logl(1e8L) - EULER) < 1e-8L);
    cout << "\nThe difference H(n) - ln n approaches 0.577216, the Euler constant.\n\n";

    cout << "| n | steps of the sieve loop | n * ln n | steps / n |\n|---:|---:|---:|---:|\n";
    for (ll n : {10LL, 100LL, 1000LL, 100000LL, 10000000LL}) {
        ll steps = sieveSteps(n);
        assert(steps == sieveStepsByFloors(n));
        double ratio = (double)steps / n;
        assert(ratio <= 1 + log((double)n) + 1e-9 && ratio >= log((double)n + 1) - 1e-9);
        cout << "| " << n << " | " << steps << " | " << (ll)(n * log((double)n)) << " | " << ratio << " |\n";
    }
    cout << "\n";

    cout << "| overhang in book lengths | books needed |\n|---:|---:|\n";
    int need[4] = {0, 0, 0, 0};
    for (int len = 1; len <= 3; ++len) {
        need[len] = booksForOverhang(len);
        cout << "| " << len << " | " << need[len] << " |\n";
    }
    assert(need[1] == 4 && need[2] == 31 && need[3] == 227);
    cout << "\nEach extra book length of overhang costs about e^2 = 7.4 times as many books as the one before.\n\n";

    // The harmonic sum over primes grows like ln ln n, far more slowly.
    int N = 1000000;
    vector<bool> composite(N + 1, false);
    long double overPrimes = 0;
    for (int i = 2; i <= N; ++i) {
        if (composite[i]) continue;
        overPrimes += 1.0L / i;
        for (ll m = (ll)i * i; m <= N; m += i) composite[m] = true;
    }
    cout << "Sum of 1/p over the primes up to 10^6: " << (double)overPrimes << " (ln ln 10^6 + 0.2615 = " << (double)(logl(logl(1e6L)) + 0.2615L) << ")\n";
    assert(fabsl(overPrimes - (logl(logl(1e6L)) + 0.2615L)) < 0.01L);
}
