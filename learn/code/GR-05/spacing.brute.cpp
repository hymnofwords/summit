// Brute force: try every way to split the towns into exactly k groups and keep the best spacing.
#include <bits/stdc++.h>
using namespace std;
int n, m, k, best = -1;
vector<array<int, 3>> e;
vector<int> g;
void rec(int v, int used) {
    if (v > n) {
        if (used != k) return;
        int sp = INT_MAX;
        for (auto [a, b, w] : e)
            if (g[a] != g[b]) sp = min(sp, w);
        if (sp != INT_MAX) best = max(best, sp);
        return;
    }
    for (int c = 0; c <= used && c < k; ++c) {
        g[v] = c;
        rec(v + 1, max(used, c + 1));
    }
}
int main() {
    cin >> n >> m >> k;
    e.resize(m);
    for (auto& [a, b, w] : e) cin >> a >> b >> w;
    g.assign(n + 1, 0);
    rec(1, 0);
    cout << best << "\n";
}
