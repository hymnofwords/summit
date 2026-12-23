#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<int> parent(n, -1);
    for (int v = 1; v < n; ++v) cin >> parent[v];
    int best = 0;
    for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
        vector<int> deg(n, 0);
        bool ok = true;
        for (int v = 1; v < n; ++v)
            if (mask >> (v - 1) & 1) ok &= ++deg[v] < 2, ok &= ++deg[parent[v]] < 2;
        if (ok) best = max(best, __builtin_popcount(mask));
    }
    cout << best << "\n";
}
