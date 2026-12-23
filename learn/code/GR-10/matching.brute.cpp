#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int bruteMatching(int l, int r, const vector<int>& mask) {
    vector<int> best(1 << r, -1);
    best[0] = 0;
    for (int u = 0; u < l; ++u) {
        vector<int> next = best;                          // leave u single
        for (int used = 0; used < (1 << r); ++used)
            if (best[used] >= 0)
                for (int v = 0; v < r; ++v)
                    if ((mask[u] >> v & 1) && !(used >> v & 1)) next[used | 1 << v] = max(next[used | 1 << v], best[used] + 1);
        best = next;
    }
    return *max_element(best.begin(), best.end());
}
int main() {
    int l, r, m;
    cin >> l >> r >> m;
    vector<int> mask(l, 0);
    while (m--) { int u, v; cin >> u >> v; mask[u - 1] |= 1 << (v - 1); }
    cout << bruteMatching(l, r, mask) << "\n";
}
