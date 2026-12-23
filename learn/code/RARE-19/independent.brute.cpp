#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<int> adj(n, 0);
    while (m--) {
        int a, b;
        cin >> a >> b;
        adj[a - 1] |= 1 << (b - 1);
        adj[b - 1] |= 1 << (a - 1);
    }
    int best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        bool fine = true;
        for (int v = 0; v < n; ++v)
            if (mask >> v & 1) fine &= (adj[v] & mask) == 0;
        if (fine) best = max(best, __builtin_popcount(mask));
    }
    cout << best << "\n";
}
