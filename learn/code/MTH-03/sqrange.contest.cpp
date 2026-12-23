#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll f2(ll n) {                                    // divide before multiplying, so nothing overflows
    ll a = n, b = n + 1, c = 2 * n + 1;
    if (a % 2 == 0) a /= 2; else b /= 2;
    if (a % 3 == 0) a /= 3; else if (b % 3 == 0) b /= 3; else c /= 3;
    return a * b * c;
}
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ll l, r;
        scanf("%lld %lld", &l, &r);
        printf("%lld %lld\n", (l + r) * (r - l + 1) / 2, f2(r) - f2(l - 1));
    }
}
