// Lockers, contest version: floating square root, then repair the rounding.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        long long n;
        scanf("%lld", &n);
        // [region snippet]
        long long r = (long long)sqrtl((long double)n);
        while (r * r > n) --r;
        while ((r + 1) * (r + 1) <= n) ++r;
        // [endregion]
        printf("%lld\n", r);
    }
}
