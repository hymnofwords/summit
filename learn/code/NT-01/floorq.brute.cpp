#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ll a, b;
        scanf("%lld %lld", &a, &b);
        // walk k until k * b <= a < (k + 1) * b, using 128-bit values and a binary search on k
        __int128 lo = -2000000000000000000LL, hi = 2000000000000000000LL;
        while (lo < hi) {
            __int128 mid = lo + (hi - lo + 1) / 2;
            if (mid * b <= a) lo = mid; else hi = mid - 1;
        }
        ll fl = (ll)lo;
        ll md = (ll)((__int128)a - lo * b);
        ll ce = md == 0 ? fl : fl + 1;
        printf("%lld %lld %lld\n", fl, ce, md);
    }
}
