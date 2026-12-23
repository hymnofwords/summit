// Dismantling roads, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<array<int, 3>> e(m);
    for (auto& [a, b, w] : e) scanf("%d %d %d", &a, &b, &w);
    // [region snippet]
    vector<int> ord(m);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int x, int y) { return e[x][2] != e[y][2] ? e[x][2] > e[y][2] : x > y; });
    vector<char> open(m, 1);
    int closed = 0;
    long long saved = 0;
    for (int id : ord) {
        open[id] = 0;
        vector<vector<int>> g(n + 1);
        for (int i = 0; i < m; ++i)
            if (open[i]) g[e[i][0]].push_back(e[i][1]), g[e[i][1]].push_back(e[i][0]);
        vector<char> seen(n + 1, 0);
        vector<int> st = {1};
        seen[1] = 1;
        int cnt = 0;
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            ++cnt;
            for (int u : g[v])
                if (!seen[u]) seen[u] = 1, st.push_back(u);
        }
        if (cnt == n) ++closed, saved += e[id][2];
        else open[id] = 1;
    }
    // [endregion]
    printf("%d %lld\n", closed, saved);
}
