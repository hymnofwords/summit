// Reach within a limit, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, q;
    scanf("%d %d %d", &n, &m, &q);
    vector<array<int, 3>> e(m);
    for (auto& [w, a, b] : e) scanf("%d %d %d", &a, &b, &w);
    // [region snippet]
    sort(e.begin(), e.end());
    const int LG = 20;
    int N = 2 * n + 1, cnt = n;
    vector<int> p(N), val(N, 0), leaf(N, 0);
    vector<array<int, 20>> up(N);
    for (auto& u : up) u.fill(0);
    iota(p.begin(), p.end(), 0);
    for (int v = 1; v <= n; ++v) leaf[v] = 1;
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    for (auto& [w, a, b] : e) {
        int x = find(a), y = find(b);
        if (x == y) continue;
        ++cnt;
        val[cnt] = w, leaf[cnt] = leaf[x] + leaf[y];
        p[x] = p[y] = cnt, up[x][0] = up[y][0] = cnt;
    }
    for (int j = 1; j < LG; ++j)
        for (int x = 1; x <= cnt; ++x) up[x][j] = up[up[x][j - 1]][j - 1];
    auto reach = [&](int v, int lim) {
        for (int j = LG - 1; j >= 0; --j)
            if (up[v][j] && val[up[v][j]] <= lim) v = up[v][j];
        return leaf[v];
    };
    // [endregion]
    while (q--) {
        int v, d;
        scanf("%d %d", &v, &d);
        printf("%d\n", reach(v, d));
    }
}
