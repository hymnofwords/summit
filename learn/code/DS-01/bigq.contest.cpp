#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<ll> a(n);
    for (ll& x : a) scanf("%lld", &x);
    sort(a.begin(), a.end());
    while (q--) {
        ll v;
        scanf("%lld", &v);
        auto r = equal_range(a.begin(), a.end(), v);
        printf("%d\n", (int)(r.second - r.first));
    }
}
