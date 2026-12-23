#include <bits/stdc++.h>
using namespace std;
// The formula for the number of different values of floor(n / k), checked against the definition.
int main() {
    printf("| n | by the definition (n steps) | by the formula |\n|---:|---:|---:|\n");
    for (long long n : {10LL, 99LL, 100LL, 1000LL, 12345LL, 100000LL, 1000000LL}) {
        set<long long> seen;
        for (long long k = 1; k <= n; ++k) seen.insert(n / k);
        long long s = (long long)sqrtl((long double)n);
        while (s * s > n) --s;
        while ((s + 1) * (s + 1) <= n) ++s;
        long long formula = n >= s * (s + 1) ? 2 * s : 2 * s - 1;
        printf("| %lld | %zu | %lld |\n", n, seen.size(), formula);
    }
    int mismatches = 0;
    for (int n = 1; n <= 20000; ++n) {
        int count = 0, last = -1;
        for (int k = 1; k <= n; ++k) { int v = n / k; if (v != last) { ++count; last = v; } }
        long long s = (long long)sqrtl((long double)n);
        while (s * s > n) --s;
        while ((s + 1) * (s + 1) <= n) ++s;
        long long formula = n >= s * (s + 1) ? 2 * s : 2 * s - 1;
        mismatches += count != formula;
    }
    printf("\nEvery n from 1 to 20000 was also compared: mismatches %d.\n", mismatches);
}
