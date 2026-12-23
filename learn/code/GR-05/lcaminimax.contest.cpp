// Minimax by LCA, contest version.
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
    vector<int> p(N), val(N, 0), dep(N, 0);
    vector<array<int, 20>> up(N);
    for (auto& u : up) u.fill(0);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    for (auto& [w, a, b] : e) {
        int x = find(a), y = find(b);
        if (x == y) continue;
        ++cnt;
        val[cnt] = w;
        p[x] = p[y] = cnt, up[x][0] = up[y][0] = cnt;
    }
    for (int x = cnt; x >= 1; --x) dep[x] = up[x][0] ? dep[up[x][0]] + 1 : 0;
    for (int j = 1; j < LG; ++j)
        for (int x = 1; x <= cnt; ++x) up[x][j] = up[up[x][j - 1]][j - 1];
    auto minimax = [&](int a, int b) {
        if (a == b) return 0;
        if (find(a) != find(b)) return -1;
        if (dep[a] < dep[b]) swap(a, b);
        for (int j = LG - 1; j >= 0; --j)
            if (dep[a] - (1 << j) >= dep[b]) a = up[a][j];
        if (a == b) return val[a];
        for (int j = LG - 1; j >= 0; --j)
            if (up[a][j] != up[b][j]) a = up[a][j], b = up[b][j];
        return val[up[a][0]];
    };
    // [endregion]
    while (q--) {
        int a, b;
        scanf("%d %d", &a, &b);
        printf("%d\n", minimax(a, b));
    }
}
