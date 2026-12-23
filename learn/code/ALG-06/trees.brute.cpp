#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b;
    ll count = 0;
    for (int mask = 0; mask < (1 << m); ++mask) {
        if (__builtin_popcount(mask) != n - 1) continue;
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
        bool ok = true;
        for (int i = 0; i < m; ++i)
            if (mask >> i & 1) {
                int a = f(e[i].first), b = f(e[i].second);
                if (a == b) ok = false;
                else p[a] = b;
            }
        count += ok;
    }
    cout << count << "\n";
}
