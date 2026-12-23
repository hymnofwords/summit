#include <bits/stdc++.h>
using namespace std;
// [region solve]
int fewestRides(const vector<long long>& w, long long x) {
    int n = w.size();
    // best[mask] = (rides, load of the last ride): fewer rides first, then a lighter last ride
    vector<pair<int, long long>> best(1 << n, {n + 1, 0});
    best[0] = {1, 0};
    for (int mask = 1; mask < (1 << n); ++mask)
        for (int p = 0; p < n; ++p) {
            if (!(mask >> p & 1)) continue;
            auto [rides, load] = best[mask ^ 1 << p];      // person p goes in last
            if (load + w[p] <= x) load += w[p];
            else ++rides, load = w[p];                     // p opens a new ride
            best[mask] = min(best[mask], {rides, load});
        }
    return n == 0 ? 0 : best.back().first;
}
// [endregion]
int main() {
    int n;
    long long x;
    cin >> n >> x;
    vector<long long> w(n);
    for (auto& v : w) cin >> v;
    cout << fewestRides(w, x) << "\n";
}
