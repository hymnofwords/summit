#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n);
    for (ll& x : a) scanf("%lld", &x);
    for (int i = 0; i < n; ++i) {
        ll best = -1;
        for (int p = 0; p <= i; ++p)
            for (int q = p + 1; q <= i; ++q) {
                ll g = llabs(a[p] - a[q]);
                if (best < 0 || g < best) best = g;
            }
        printf("%lld\n", best);
    }
}
