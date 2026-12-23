// Runner-up network, contest version.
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
    vector<vector<int>> mx(n + 1, vector<int>(n + 1, 0));
    for (int s = 1; s <= n; ++s) {
        vector<array<int, 2>> st = {{s, 0}};
        while (!st.empty()) {
            auto [v, par] = st.back();
            st.pop_back();
            for (auto [u, w] : t[v])
                if (u != par) mx[s][u] = max(mx[s][v], w), st.push_back({u, v});
        }
    }
    long long ans = -1;
    for (int i = 0; i < m; ++i) {
        auto [w, a, b] = e[i];
        if (used[i] || a == b) continue;
        long long c = total + w - mx[a][b];
        if (ans < 0 || c < ans) ans = c;
    }
    // [endregion]
    printf("%lld\n", ans);
}
