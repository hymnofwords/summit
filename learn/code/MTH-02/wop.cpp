// Smallest counterexample, and a measure that must hit its floor.
#include <bits/stdc++.h>
using namespace std;

// [region smallest-divisor]
// The smallest divisor of n that is at least 2 is always prime. If it were not, one of its own divisors
// would be a smaller divisor of n that is at least 2, which the choice of "smallest" forbids.
long long smallestDivisor(long long n) {
    for (long long d = 2; d <= n; ++d)
        if (n % d == 0) return d;
    return n;
}
// [endregion]

// [region euclid-measure]
// Each step replaces (a, b) by (b, a % b). The second number is a whole number that strictly shrinks,
// so it cannot go on for ever: it reaches 0.
long long gcdTrace(long long a, long long b, vector<pair<long long, long long>>& steps) {
    while (b != 0) {
        steps.push_back({a, b});
        long long next = a % b;
        assert(next < b);                 // the measure goes down
        a = b;
        b = next;
    }
    return a;
}
// [endregion]

int main() {
    // The polynomial n*n + n + 41 is prime for n = 0..39, and the smallest counterexample is n = 40.
    for (long long n = 0; n <= 100; ++n) {
        long long v = n * n + n + 41;
        if (smallestDivisor(v) != v) {
            cout << "Smallest n with n*n + n + 41 not prime: n = " << n << ", value " << v << " = " << smallestDivisor(v) << " * " << v / smallestDivisor(v) << "\n\n";
            break;
        }
    }
    bool allPrime = true;
    for (long long n = 2; n <= 100000; ++n) {
        long long d = smallestDivisor(n);
        for (long long e = 2; e * e <= d; ++e)
            if (d % e == 0) allPrime = false;
    }
    cout << "Smallest divisor >= 2 is prime for every n from 2 to 100000: " << (allPrime ? "yes" : "no") << "\n\n";
    vector<pair<long long, long long>> steps;
    long long g = gcdTrace(1071, 462, steps);
    cout << "| step | a | b | measure b |\n|---:|---:|---:|---:|\n";
    for (size_t i = 0; i < steps.size(); ++i)
        cout << "| " << i + 1 << " | " << steps[i].first << " | " << steps[i].second << " | " << steps[i].second << " |\n";
    cout << "\nThe measure reaches 0 after " << steps.size() << " steps. The answer is " << g << ".\n";
}
