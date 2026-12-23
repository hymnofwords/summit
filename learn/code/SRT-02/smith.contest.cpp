#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    vector<pair<ll, ll>> j(n);                                 // (time, weight)
    for (auto& [t, w] : j) scanf("%lld %lld", &t, &w);
    sort(j.begin(), j.end(), [](const auto& a, const auto& b) { return a.first * b.second < b.first * a.second; });
    ll time = 0, cost = 0;
    for (auto [t, w] : j) { time += t; cost += w * time; }
    printf("%lld\n", cost);
    // [endregion]
}
