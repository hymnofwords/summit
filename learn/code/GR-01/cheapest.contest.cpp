// Cheapest copy of each road, contest version: a map keeps the minimum for every pair as the edges arrive.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    // [region snippet]
    unordered_map<ll, int> cheapest;                              // key a * (n + 1) + b with a < b
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        if (u == v) continue;
        ll key = (ll)min(u, v) * (n + 1) + max(u, v);
        auto it = cheapest.find(key);
        if (it == cheapest.end()) cheapest[key] = w;
        else it->second = min(it->second, w);
    }
    ll total = 0;
    for (auto& [key, w] : cheapest) total += w;
    // [endregion]
    printf("%d %lld\n", (int)cheapest.size(), total);
}
