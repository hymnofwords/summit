// Brute force: try every set of lamps.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> nb(n, 0);
    for (int v = 0; v < n; ++v) nb[v] = 1 << v;
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        --a, --b;
        nb[a] |= 1 << b;
        nb[b] |= 1 << a;
    }
    int best = n;
    for (int mask = 0; mask < (1 << n); ++mask) {
        int lit = 0;
        for (int v = 0; v < n; ++v)
            if (mask >> v & 1) lit |= nb[v];
        if (lit == (1 << n) - 1) best = min(best, __builtin_popcount(mask));
    }
    cout << best << "\n";
}
