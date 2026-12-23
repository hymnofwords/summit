// Round trips, contest version: an array of first occurrences when m is small, otherwise sort.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n; ll m;
    scanf("%d %lld", &n, &m);
    vector<ll> a(n);
    for (auto& x : a) scanf("%lld", &x);
    // [region snippet]
    vector<ll> rem(n + 1, 0);                    // remainder of each prefix sum, in 0..m-1
    for (int i = 1; i <= n; ++i) rem[i] = ((rem[i - 1] + a[i - 1]) % m + m) % m;
    vector<int> order(n + 1);
    iota(order.begin(), order.end(), 0);
    stable_sort(order.begin(), order.end(), [&](int x, int y) { return rem[x] < rem[y]; });   // equal remainders keep index order
    int best = 0;
    for (int i = 0, j; i <= n; i = j) {
        j = i;
        while (j <= n && rem[order[j]] == rem[order[i]]) ++j;
        best = max(best, order[j - 1] - order[i]);
    }
    // [endregion]
    printf("%d\n", best);
}
