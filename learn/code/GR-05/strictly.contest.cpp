// Strictly worse network, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<array<int, 3>> e(m);
    for (auto& [w, a, b] : e) scanf("%d %d %d", &a, &b, &w);
    // [region snippet]
    sort(e.begin(), e.end());
    vector<int> p(n + 1);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    vector<vector<pair<int, int>>> t(n + 1);
    vector<char> used(m, 0);
    long long total = 0;
    for (int i = 0; i < m; ++i) {
        auto [w, a, b] = e[i];
        int x = find(a), y = find(b);
        if (x != y) p[x] = y, used[i] = 1, total += w, t[a].push_back({b, w}), t[b].push_back({a, w});
    }
    vector<vector<array<int, 2>>> f(n + 1, vector<array<int, 2>>(n + 1, {-1, -1}));
    for (int s = 1; s <= n; ++s) {
        vector<array<int, 2>> st = {{s, 0}};
        while (!st.empty()) {
            auto [v, par] = st.back();
            st.pop_back();
            for (auto [u, w] : t[v])
                if (u != par) {
                    auto [a1, a2] = f[s][v];
                    f[s][u] = w > a1 ? array<int, 2>{w, a1} : w == a1 ? array<int, 2>{a1, a2} : array<int, 2>{a1, max(a2, w)};
                    st.push_back({u, v});
                }
        }
    }
    long long ans = -1;
    for (int i = 0; i < m; ++i) {
        auto [w, a, b] = e[i];
        if (used[i] || a == b) continue;
        int rem = w > f[a][b][0] ? f[a][b][0] : f[a][b][1];
        if (rem < 0) continue;
        long long c = total + w - rem;
        if (ans < 0 || c < ans) ans = c;
    }
    // [endregion]
    printf("%lld\n", ans);
}
