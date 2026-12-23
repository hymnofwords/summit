// Two facts that are proved by contradiction. The programs only show the situations, they prove nothing.
#include <bits/stdc++.h>
using namespace std;

// [region no-fraction]
// Is there a fraction p/q with p*p == 2*q*q? Try every pair up to a bound.
int countFractions(int bound) {
    int found = 0;
    for (long long q = 1; q <= bound; ++q)
        for (long long p = 1; p <= 2 * bound; ++p)
            if (p * p == 2 * q * q) ++found;
    return found;
}
// [endregion]

// [region euclid-product]
// Multiply the first k primes and add 1. No prime on the list divides the result.
long long smallestPrimeFactor(long long v) {
    for (long long d = 2; d * d <= v; ++d)
        if (v % d == 0) return d;
    return v;
}
// [endregion]

int main() {
    cout << "Pairs p, q (q up to 3000) with p*p = 2*q*q: " << countFractions(3000) << "\n\n";
    vector<long long> primes = {2, 3, 5, 7, 11, 13};
    cout << "| primes multiplied | product + 1 | smallest prime factor | on the list? |\n|---|---:|---:|---|\n";
    long long product = 1;
    for (size_t k = 0; k < primes.size(); ++k) {
        product *= primes[k];
        long long v = product + 1, f = smallestPrimeFactor(v);
        bool onList = find(primes.begin(), primes.begin() + k + 1, f) != primes.begin() + k + 1;
        string list;
        for (size_t i = 0; i <= k; ++i) list += (i ? " " : "") + to_string(primes[i]);
        cout << "| " << list << " | " << v << " | " << f << " | " << (onList ? "yes" : "no") << " |\n";
    }
}
