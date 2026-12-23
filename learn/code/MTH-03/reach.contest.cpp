#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ll a, d, S;
    scanf("%lld %lld %lld", &a, &d, &S);
    ll lo = 1, hi = S;
    if (d > 0) hi = min(hi, 1500000000LL);
    while (lo < hi) {
        ll m = (lo + hi) / 2;
        __int128 s = (__int128)m * (2 * (__int128)a + (__int128)(m - 1) * d) / 2;
        if (s >= S) hi = m; else lo = m + 1;
    }
    printf("%lld\n", lo);
}
