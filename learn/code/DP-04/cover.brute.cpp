#include <bits/stdc++.h>
using namespace std;
int main() {
    int m, n;
    cin >> m >> n;
    vector<long long> cost(n);
    vector<int> has(n, 0);
    for (int i = 0; i < n; ++i) {
        int k;
        cin >> cost[i] >> k;
        while (k--) { int s; cin >> s; has[i] |= 1 << (s - 1); }
    }
    long long best = -1;
    for (int team = 0; team < (1 << n); ++team) {
        int got = 0; long long s = 0;
        for (int i = 0; i < n; ++i)
            if (team >> i & 1) got |= has[i], s += cost[i];
        if (got == (1 << m) - 1 && (best < 0 || s < best)) best = s;
    }
    cout << best << "\n";
}
