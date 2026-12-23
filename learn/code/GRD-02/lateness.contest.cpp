#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    vector<pair<ll, ll>> v(n);                               // store (due, duration) so the default sort is by due date
    for (auto& [d, t] : v) scanf("%lld %lld", &t, &d);
    sort(v.begin(), v.end());
    ll clock = 0, worst = 0;
    for (auto [d, t] : v) worst = max(worst, (clock += t) - d);
    printf("%lld\n", worst);
    // [endregion]
}
