#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n);
    for (ll& x : a) scanf("%lld", &x);
    ll best = LLONG_MIN;
    for (int l = 0; l < n; ++l) {
        ll sum = 0, smallest = LLONG_MAX;
        for (int r = l; r < n; ++r) {
            sum += a[r];
            smallest = min(smallest, a[r]);
            best = max(best, sum);
            if (r > l) best = max(best, sum - smallest);
        }
    }
    printf("%lld\n", best);
}
