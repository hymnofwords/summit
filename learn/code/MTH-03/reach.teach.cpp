// reach: a, d, S. The terms a, a + d, a + 2d, ... are added one after another.
// Print the smallest number of terms whose sum is at least S.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;
lll sumOfFirst(ll a, ll d, ll n) { return (lll)n * (2 * (lll)a + (lll)(n - 1) * d) / 2; }
int main() {
    ll a, d, S;
    scanf("%lld %lld %lld", &a, &d, &S);
    ll lo = 1, hi = S;                       // n = S terms always suffice, since every term is at least 1
    if (d > 0) hi = min(hi, 1500000000LL);   // with d >= 1 the sum passes 10^18 by n = 1.5 * 10^9, and the products stay small
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (sumOfFirst(a, d, mid) >= S) hi = mid; else lo = mid + 1;
    }
    printf("%lld\n", lo);
}
