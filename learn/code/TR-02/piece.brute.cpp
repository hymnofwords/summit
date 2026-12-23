// Brute force: every set of k towns, kept only if connected.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    cin >> n >> k;
    vector<long long> val(n);
    for (auto& x : val) cin >> x;
    vector<int> nb(n, 0);
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        --a, --b;
        nb[a] |= 1 << b;
        nb[b] |= 1 << a;
    }
    long long best = LLONG_MIN;
    for (int mask = 1; mask < (1 << n); ++mask) {
        if (__builtin_popcount(mask) != k) continue;
        int seen = mask & -mask;
        for (bool ch = true; ch;) {
            ch = false;
            for (int v = 0; v < n; ++v)
                if ((seen >> v & 1) && (nb[v] & mask & ~seen)) seen |= nb[v] & mask, ch = true;
        }
        if (seen != mask) continue;
        long long s = 0;
        for (int v = 0; v < n; ++v)
            if (mask >> v & 1) s += val[v];
        best = max(best, s);
    }
    cout << best << "\n";
}
