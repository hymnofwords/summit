#include <bits/stdc++.h>
using namespace std;
// Counting modular multiplications: one Fermat power per number, against the linear table, for the inverses of 1..n.
int main() {
    printf("| n | multiplications with one power per number | multiplications with the linear table |\n|---:|---:|---:|\n");
    const long long p = 1000000007;
    int bits = 64 - __builtin_clzll(p - 2), ones = __builtin_popcountll(p - 2);
    for (long long n : {1000LL, 100000LL, 1000000LL}) {
        long long power = n * (bits + ones), table = n * 2;   // table: (p / i) * inv[p % i], then % p: two products per entry
        printf("| %lld | %lld | %lld |\n", n, power, table);
    }
    printf("\nOne power of p-2 = %lld takes %d squarings and %d extra multiplications.\n", p - 2, bits, ones);
}
