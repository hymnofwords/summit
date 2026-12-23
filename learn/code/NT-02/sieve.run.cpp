#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// Crossings made by the sieve (starting at p*p) against n, the prime counts, and the memory of three layouts.
int main() {
    printf("| n | primes up to n | crossings made | crossings per n | one byte each | one bit each | odd numbers only, one bit each |\n|---:|---:|---:|---:|---:|---:|---:|\n");
    for (int n : {1000, 100000, 10000000}) {
        vector<char> alive(n + 1, 1);
        ll crossings = 0;
        for (ll p = 2; p * p <= n; ++p)
            if (alive[p]) for (ll m = p * p; m <= n; m += p) { alive[m] = 0; ++crossings; }
        int primes = 0;
        for (int x = 2; x <= n; ++x) primes += alive[x];
        printf("| %d | %d | %lld | %.2f | %.1f KB | %.1f KB | %.1f KB |\n", n, primes, crossings, (double)crossings / n, (n + 1) / 1024.0, (n + 1) / 8 / 1024.0, (n / 2 + 1) / 8 / 1024.0);
    }
    printf("\nAt n = 10^8 the same three layouts need about 97,656 KB, 12,207 KB and 6,104 KB.\n");
}
