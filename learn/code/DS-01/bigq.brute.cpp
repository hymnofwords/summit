#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<ll> a(n);
    for (ll& x : a) scanf("%lld", &x);
    while (q--) {
        ll v;
        scanf("%lld", &v);
        int c = 0;
        for (ll x : a) c += x == v;
        printf("%d\n", c);
    }
}
