#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n), b(n);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &a[i], &b[i]);
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    ll best = LLONG_MAX;
    do {
        ll ta = 0, tb = 0;
        for (int i : p) { ta += a[i]; tb = max(tb, ta) + b[i]; }
        best = min(best, tb);
    } while (next_permutation(p.begin(), p.end()));
    printf("%lld\n", best);
}
