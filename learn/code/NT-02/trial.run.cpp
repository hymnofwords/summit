#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// 2000 random numbers up to 10^12: trial divisions needed by every d, by the 6k-1 / 6k+1 candidates, and by the primes only.
int main() {
    mt19937_64 rng(2024);
    vector<int> primes;
    vector<char> comp(1000001, 0);
    for (int i = 2; i <= 1000000; ++i) { if (comp[i]) continue; primes.push_back(i); for (ll m = (ll)i * i; m <= 1000000; m += i) comp[m] = 1; }
    ll every = 0, wheel = 0, listed = 0;
    int q = 2000;
    for (int t = 0; t < q; ++t) {
        ll x0 = 2 + rng() % 999999999999LL;
        ll x = x0;
        for (ll d = 2; d * d <= x; ++d) { ++every; while (x % d == 0) x /= d; }
        x = x0;
        ++wheel; while (x % 2 == 0) x /= 2;
        ++wheel; while (x % 3 == 0) x /= 3;
        for (ll d = 5; d * d <= x; d += 6) { wheel += 2; while (x % d == 0) x /= d; while (x % (d + 2) == 0) x /= d + 2; }
        x = x0;
        for (int p : primes) { if ((ll)p * p > x) break; ++listed; while (x % p == 0) x /= p; }
    }
    printf("| method | divisions per number (average of %d numbers) |\n|---|---:|\n", q);
    printf("| every d from 2 | %.0f |\n| 2, 3, then 6k - 1 and 6k + 1 | %.0f |\n| primes up to 10^6 only | %.0f |\n", (double)every / q, (double)wheel / q, (double)listed / q);
    printf("\nThe prime list holds %zu numbers. The worst case, a prime near 10^12, needs 78498 divisions with the list and about 333,000 with the 6k +- 1 candidates.\n", primes.size());
}
