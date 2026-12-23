#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ll l, r;
        scanf("%lld %lld", &l, &r);
        ll s1 = 0, s2 = 0;
        for (ll i = l; i <= r; ++i) { s1 += i; s2 += i * i; }
        printf("%lld %lld\n", s1, s2);
    }
}
