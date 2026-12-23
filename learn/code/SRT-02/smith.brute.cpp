#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> t(n), w(n);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &t[i], &w[i]);
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    ll best = LLONG_MAX;
    do {
        ll time = 0, cost = 0;
        for (int i : p) { time += t[i]; cost += w[i] * time; }
        best = min(best, cost);
    } while (next_permutation(p.begin(), p.end()));
    printf("%lld\n", best);
}
