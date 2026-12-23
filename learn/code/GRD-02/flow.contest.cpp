#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    // One sort with a tuple key: group 0 (a <= b) by a ascending, group 1 (a > b) by b descending.
    vector<tuple<int, ll, ll, ll>> v;
    for (int i = 0; i < n; ++i) {
        ll a, b;
        scanf("%lld %lld", &a, &b);
        v.push_back(a <= b ? make_tuple(0, a, a, b) : make_tuple(1, -b, a, b));
    }
    sort(v.begin(), v.end());
    ll ta = 0, tb = 0;
    for (auto& [g, key, a, b] : v) { ta += a; tb = max(tb, ta) + b; }
    printf("%lld\n", tb);
    // [endregion]
}
