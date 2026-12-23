// Factorisation by smallest prime factor, contest version: the sieve of primes only, spf filled by the linear rule.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int q;
    scanf("%d", &q);
    vector<int> xs(q);
    int top = 2;
    for (int& x : xs) { scanf("%d", &x); top = max(top, x); }
    // [region snippet]
    vector<int> spf(top + 1, 0), primes;
    for (int i = 2; i <= top; ++i) {
        if (!spf[i]) { spf[i] = i; primes.push_back(i); }
        for (int p : primes) {                           // each composite is reached once, by its smallest prime
            if (p > spf[i] || (long long)i * p > top) break;
            spf[i * p] = p;
        }
    }
    // [endregion]
    for (int x : xs) {
        string line;
        while (x > 1) {
            int p = spf[x], e = 0;
            while (x % p == 0) x /= p, ++e;
            if (!line.empty()) line += ' ';
            line += to_string(p) + " " + to_string(e);
        }
        puts(line.c_str());
    }
}
