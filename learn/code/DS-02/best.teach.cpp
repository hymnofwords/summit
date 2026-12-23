// best: n values. Choose a non-empty stretch of consecutive values and delete at most one value from inside it
// (at least one value must remain). Print the largest possible sum of what remains.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n);
    for (ll& x : a) scanf("%lld", &x);
    ll keep = a[0], skip = LLONG_MIN, best = a[0];
    for (int i = 1; i < n; ++i) {
        ll newSkip = skip == LLONG_MIN ? keep : max(keep, skip + a[i]);
        ll newKeep = max(a[i], keep + a[i]);
        keep = newKeep;
        skip = newSkip;
        best = max({best, keep, skip});
    }
    printf("%lld\n", best);
}
