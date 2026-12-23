// roof: n cells, all 0. m strokes "l r x" (1-based, inclusive) each add x to every cell from l to r.
// Print: the largest final value, the first cell that holds it, and the sum of all final values.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<ll> D(n + 2, 0);
    while (m--) {
        int l, r;
        ll x;
        scanf("%d %d %lld", &l, &r, &x);
        D[l] += x;
        D[r + 1] -= x;
    }
    ll run = 0, best = LLONG_MIN, total = 0;
    int where = 0;
    for (int i = 1; i <= n; ++i) {
        run += D[i];
        total += run;
        if (run > best) { best = run; where = i; }
    }
    printf("%lld %d %lld\n", best, where, total);
}
