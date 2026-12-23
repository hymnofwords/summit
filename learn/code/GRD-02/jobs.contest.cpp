#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int parent_[200005];
int findFree(int x) { return parent_[x] == x ? x : parent_[x] = findFree(parent_[x]); }
int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    // The other classic way: richest job first, into the latest free slot at or before its due slot.
    vector<pair<ll, ll>> v(n);                               // (pay, due)
    for (auto& [p, d] : v) scanf("%lld %lld", &d, &p);
    sort(v.rbegin(), v.rend());
    for (int i = 0; i <= n; ++i) parent_[i] = i;             // parent_[s] = latest free slot <= s (0 means none)
    ll total = 0;
    for (auto [p, d] : v) {
        int slot = findFree((int)min<ll>(d, n));
        if (slot > 0) { total += p; parent_[slot] = slot - 1; }
    }
    printf("%lld\n", total);
    // [endregion]
}
