#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// Factorising 600851475143 with a list of primes: which primes are tried, which divide, when the loop stops.
int main() {
    ll x = 600851475143LL, start = x;
    vector<int> primes;
    vector<char> comp(1000001, 0);
    for (int i = 2; i <= 1000000; ++i) { if (comp[i]) continue; primes.push_back(i); for (ll m = (ll)i * i; m <= 1000000; m += i) comp[m] = 1; }
    printf("| prime p | what is left before | p * p <= left? | p divides? |\n|---:|---:|---|---|\n");
    int tried = 0, shown = 0;
    for (int p : primes) {
        if ((ll)p * p > x) break;
        ++tried;
        bool div = x % p == 0;
        if (div || tried <= 3) { printf("| %d | %lld | yes | %s |\n", p, x, div ? "yes" : "no"); ++shown; }
        if (div) while (x % p == 0) x /= p;
    }
    printf("\nTried %d primes (only the first three and the dividing ones are listed). The loop stopped because the next prime squared is above %lld.\n", tried, x);
    printf("What is left is %lld, which is prime, so the factorisation of %lld has the factors listed above and %lld.\n", x, start, x);
}
