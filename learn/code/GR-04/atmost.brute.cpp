// Brute force: try every walk with at most k roads by depth-first search.
#include <bits/stdc++.h>
using namespace std;
int n, m, k;
vector<array<int, 3>> e;
long long best = LLONG_MAX;
void go(int v, int used, long long cost) {
    if (v == n) best = min(best, cost);
    if (used == k) return;
    for (auto& x : e) if (x[0] == v) go(x[1], used + 1, cost + x[2]);
}
int main() {
    cin >> n >> m >> k;
    e.resize(m);
    for (auto& x : e) cin >> x[0] >> x[1] >> x[2];
    go(1, 0, 0);
    cout << (best == LLONG_MAX ? -1 : best) << "\n";
}
