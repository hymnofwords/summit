// Brute force: try every set of roads, keep the ones without a cycle, take the best total.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<int, 3>> e(m);
    for (auto& [a, b, w] : e) cin >> a >> b >> w;
    long long best = 0;
    for (int mask = 0; mask < (1 << m); ++mask) {
        vector<int> p(n + 1);
        iota(p.begin(), p.end(), 0);
        function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
        bool ok = true;
        long long t = 0;
        for (int i = 0; i < m; ++i)
            if (mask >> i & 1) {
                int x = find(e[i][0]), y = find(e[i][1]);
                if (x == y) ok = false;
                p[x] = y;
                t += e[i][2];
            }
        if (ok) best = max(best, t);
    }
    cout << best << "\n";
}
