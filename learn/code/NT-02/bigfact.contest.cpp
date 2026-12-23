// Factorising big numbers, contest version: no sieve, trial division by 2, 3 and then 6k - 1, 6k + 1.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ll x;
        scanf("%lld", &x);
        // [region snippet]
        ll largest = 1;
        int distinct = 0;
        auto strip = [&](ll p) {
            if (x % p) return;
            largest = p;
            ++distinct;
            while (x % p == 0) x /= p;
        };
        strip(2);
        strip(3);
        for (ll d = 5; d * d <= x; d += 6) { strip(d); strip(d + 2); }   // candidates 5, 7, 11, 13, 17, 19, ...
        if (x > 1) { largest = x; ++distinct; }
        // [endregion]
        printf("%lld %d\n", largest, distinct);
    }
}
