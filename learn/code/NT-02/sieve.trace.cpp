#include <bits/stdc++.h>
using namespace std;
// The sieve of Eratosthenes for n = 50, one prime at a time.
int main() {
    int n = 50;
    vector<char> alive(n + 1, 1);
    alive[0] = alive[1] = 0;
    printf("| step | prime p | new numbers crossed out (from p*p, step p) | still alive |\n|---:|---:|---|---:|\n");
    int step = 0, count = n - 1;
    for (int p = 2; p * p <= n; ++p) {
        if (!alive[p]) continue;
        string crossed;
        int c = 0;
        for (int m = p * p; m <= n; m += p)
            if (alive[m]) { alive[m] = 0; crossed += (crossed.empty() ? "" : ", ") + to_string(m); ++c; }
        count -= c;
        printf("| %d | %d | %s | %d |\n", ++step, p, crossed.c_str(), count);
    }
    printf("\nPrimes up to %d (%d of them):", n, count);
    for (int x = 2; x <= n; ++x) if (alive[x]) printf(" %d", x);
    printf("\n\nThe loop over p stops at 7 because 11 * 11 = 121 is already above %d.\n", n);
}
