// sqrange: q queries "l r". For each print the sum of i and the sum of i^2 for i = l..r.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;
ll sumI(ll n) { return n * (n + 1) / 2; }
lll sumI2(ll n) { return (lll)n * (n + 1) * (2 * n + 1) / 6; }
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ll l, r;
        scanf("%lld %lld", &l, &r);
        printf("%lld %lld\n", sumI(r) - sumI(l - 1), (ll)(sumI2(r) - sumI2(l - 1)));
    }
}
