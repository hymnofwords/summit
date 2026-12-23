// Build plan, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, t;
    scanf("%d %d %d", &n, &m, &t);
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[b].push_back(a);
    }
    for (auto& l : g) sort(l.begin(), l.end());
    // [region snippet]
    vector<int> plan, it(n + 1), st = {t};
    vector<char> seen(n + 1);
    seen[t] = 1;
    while (!st.empty()) {
        int u = st.back();
        if (it[u] < (int)g[u].size()) {
            int v = g[u][it[u]++];
            if (!seen[v]) seen[v] = 1, st.push_back(v);
        } else {
            plan.push_back(u);
            st.pop_back();
        }
    }
    // [endregion]
    printf("%d\n", (int)plan.size());
    for (size_t i = 0; i < plan.size(); ++i) printf("%d%c", plan[i], i + 1 < plan.size() ? ' ' : '\n');
}
