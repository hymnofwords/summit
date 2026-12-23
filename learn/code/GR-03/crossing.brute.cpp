// Brute force: relax every legal crossing from every state until no distance changes.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, p;
    cin >> n >> p;
    vector<pair<int, int>> bad(p);
    for (auto& x : bad) cin >> x.first >> x.second;
    // left[i] / right[i] describe who stands where, rebuilt from the mask each time
    auto safe = [&](int s) {
        int farmerSide = s >> n & 1;
        for (auto [a, b] : bad) {
            int sa = s >> (a - 1) & 1, sb = s >> (b - 1) & 1;
            if (sa == sb && sa != farmerSide) return false;
        }
        return true;
    };
    const int INF = 1e9;
    vector<int> d(1 << (n + 1), INF);
    d[0] = 0;
    for (bool changed = true; changed;) {
        changed = false;
        for (int s = 0; s < (1 << (n + 1)); ++s) {
            if (d[s] == INF) continue;
            int side = s >> n & 1;
            vector<int> to = {s ^ (1 << n)};
            for (int i = 0; i < n; ++i) if ((s >> i & 1) == side) to.push_back(s ^ (1 << n) ^ (1 << i));
            for (int t : to) if (safe(t) && d[s] + 1 < d[t]) { d[t] = d[s] + 1; changed = true; }
        }
    }
    int goal = (1 << (n + 1)) - 1;
    cout << (d[goal] == INF ? -1 : d[goal]) << "\n";
}
