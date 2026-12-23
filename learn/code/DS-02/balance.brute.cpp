#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n);
    for (ll& x : a) scanf("%lld", &x);
    int first = -1, zeros = 0;
    ll lowest = LLONG_MAX;
    for (int k = 1; k <= n; ++k) {
        ll s = 0;
        for (int i = 0; i < k; ++i) s += a[i];       // the balance after k moves, recomputed from scratch
        lowest = min(lowest, s);
        if (s < 0 && first == -1) first = k;
        if (s == 0) ++zeros;
    }
    printf("%d %lld %d\n", first, lowest, zeros);
}
