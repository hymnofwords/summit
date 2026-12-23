// Quiet stretches, contest version: sort the balances and add c(c-1)/2 for every group of c equal ones.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n;
    scanf("%d", &n);
    vector<ll> pre(n + 1, 0);
    for (int i = 1; i <= n; ++i) { ll x; scanf("%lld", &x); pre[i] = pre[i - 1] + x; }
    // [region snippet]
    sort(pre.begin(), pre.end());
    ll count = 0;
    for (int i = 0, j; i <= n; i = j) {
        j = i;
        while (j <= n && pre[j] == pre[i]) ++j;
        ll c = j - i;
        count += c * (c - 1) / 2;                // choose any two moments from the group
    }
    // [endregion]
    printf("%lld\n", count);
}
