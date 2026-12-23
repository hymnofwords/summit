#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ll x;
        scanf("%lld", &x);
        ll s = (ll)sqrtl((long double)x);                 // a floating-point guess, then fixed exactly
        while ((__int128)s * s > x) --s;
        while ((__int128)(s + 1) * (s + 1) <= x) ++s;
        ll c = (ll)cbrtl((long double)x);
        while ((__int128)c * c * c > x) --c;
        while ((__int128)(c + 1) * (c + 1) * (c + 1) <= x) ++c;
        printf("%lld %lld\n", s, c);
    }
}
