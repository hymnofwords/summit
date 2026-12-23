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
    auto isClique = [&](int mask) {
        for (int v = 0; v < n; ++v)
            if (mask >> v & 1 && (adj[v] & mask) != (mask & ~(1 << v))) return false;
        return true;
    };
    int total = 0;
    for (int mask = 1; mask < (1 << n); ++mask) {
        if (!isClique(mask)) continue;
        bool maximal = true;
        for (int v = 0; v < n; ++v)
            if (!(mask >> v & 1)) maximal &= !isClique(mask | 1 << v);
        total += maximal;
    }
    cout << total << "\n";
}
