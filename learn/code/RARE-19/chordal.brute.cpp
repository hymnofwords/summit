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
    bool chordal = true;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (__builtin_popcount(mask) < 4) continue;
        bool two = true;
        for (int v = 0; v < n; ++v)
            if (mask >> v & 1) two &= __builtin_popcount(adj[v] & mask) == 2;
        if (!two) continue;
        int reached = mask & -mask;
        for (int r = 0; r < n; ++r)
            for (int v = 0; v < n; ++v)
                if (reached >> v & 1) reached |= adj[v] & mask;
        if (reached == mask) chordal = false;
    }
    cout << (chordal ? "YES" : "NO") << "\n";
}
