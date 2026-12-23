// Passbook, contest version: sort the balances instead of using a map.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n);
    for (auto& x : a) scanf("%lld", &x);
    // [region snippet]
    vector<ll> pre(n + 1, 0);
    for (int i = 1; i <= n; ++i) pre[i] = pre[i - 1] + a[i - 1];
    vector<int> order(n + 1);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int x, int y) { return pre[x] != pre[y] ? pre[x] < pre[y] : x < y; });
    int best = 0;
    for (int i = 0, j; i <= n; i = j) {          // a group of equal balances is a run in the sorted order
        j = i;
        while (j <= n && pre[order[j]] == pre[order[i]]) ++j;
        best = max(best, order[j - 1] - order[i]);   // the largest and the smallest moment in the group
    }
    // [endregion]
    printf("%d\n", best);
}
