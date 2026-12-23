#include <bits/stdc++.h>
using namespace std;

// Visit stops 1..n, starting at stop 1, in an order that respects "a before b" rules, and minimise the travel time.
int main() {
    int n;
    cin >> n;
    vector<vector<int>> d(n, vector<int>(n));
    for (auto& row : d) for (int& x : row) cin >> x;
    int m;
    cin >> m;
    vector<pair<int, int>> rules(m);
    for (auto& r : rules) { cin >> r.first >> r.second; --r.first; --r.second; }

    vector<int> order(n);
    iota(order.begin(), order.end(), 0);                  // stop 0 (the first stop) stays in front
    long long best = -1;
    do {
        vector<int> where(n);                              // where[s] = place of stop s in the route
        for (int p = 0; p < n; ++p) where[order[p]] = p;
        bool ok = true;
        for (auto& r : rules) if (where[r.first] > where[r.second]) ok = false;   // a must come before b
        if (!ok) continue;
        long long total = 0;
        for (int p = 0; p + 1 < n; ++p) total += d[order[p]][order[p + 1]];
        if (best == -1 || total < best) best = total;
    } while (next_permutation(order.begin() + 1, order.end()));   // never move the first stop
    cout << best << "\n";
}
