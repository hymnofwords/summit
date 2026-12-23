// floorq: q queries "a b" with b > 0 and a of either sign. Print floor(a / b), ceil(a / b) and a mod b in 0..b-1.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll floorDiv(ll a, ll b) {
    ll q = a / b;
    if (a % b != 0 && a < 0) --q;
    return q;
}
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ll a, b;
        scanf("%lld %lld", &a, &b);
        ll fl = floorDiv(a, b);
        ll ce = a % b == 0 ? fl : fl + 1;
        ll md = a - fl * b;
        printf("%lld %lld %lld\n", fl, ce, md);
    }
}
