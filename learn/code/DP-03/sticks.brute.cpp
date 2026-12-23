// Brute force: every order of the cuts, simulated on a set of cut positions.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int L, k;
    cin >> L >> k;
    vector<int> c(k);
    for (auto& x : c) cin >> x;
    vector<int> order(k);
    iota(order.begin(), order.end(), 0);
    long long best = LLONG_MAX;
    do {
        set<int> walls = {0, L};
        long long cost = 0;
        for (int idx : order) {
            int x = c[idx];
            auto hi = walls.upper_bound(x);
            auto lo = prev(hi);
            cost += *hi - *lo;
            walls.insert(x);
        }
        best = min(best, cost);
    } while (next_permutation(order.begin(), order.end()));
    cout << best << "\n";
}
