#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    ll T;
    scanf("%d %lld", &n, &T);
    vector<ll> a(n);
    for (ll& x : a) scanf("%lld", &x);
    ll count = 0, best = LLONG_MIN;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (a[i] + a[j] <= T) { ++count; best = max(best, a[i] + a[j]); }
    if (count == 0) printf("0 none\n");
    else printf("%lld %lld\n", count, best);
}
