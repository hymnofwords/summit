// Fenwick hops, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        long long i, n;
        scanf("%lld %lld", &i, &n);
        // [region snippet]
        long long count = 0, last = i;
        for (; i <= n; i += i & -i) { ++count; last = i; }
        // [endregion]
        printf("%lld %lld\n", count, last);
    }
}
