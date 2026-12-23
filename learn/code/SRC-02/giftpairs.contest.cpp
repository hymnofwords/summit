#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    ll T;
    scanf("%d %lld", &n, &T);
    vector<ll> a(n);
    for (ll& x : a) scanf("%lld", &x);
    sort(a.begin(), a.end());
    ll count = 0, best = LLONG_MIN;
    for (int i = 0; i < n; ++i) {
        int hi = int(upper_bound(a.begin() + i + 1, a.end(), T - a[i]) - a.begin());   // first j > i that does not fit
        count += hi - (i + 1);
        if (hi > i + 1) best = max(best, a[i] + a[hi - 1]);
    }
    if (count == 0) printf("0 none\n");
    else printf("%lld %lld\n", count, best);
}
