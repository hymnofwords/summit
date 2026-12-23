#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> t(n), d(n);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &t[i], &d[i]);
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    ll best = LLONG_MAX;
    do {
        ll clock = 0, worst = 0;
        for (int i : p) { clock += t[i]; worst = max(worst, max(0LL, clock - d[i])); }
        best = min(best, worst);
    } while (next_permutation(p.begin(), p.end()));
    printf("%lld\n", best);
}
