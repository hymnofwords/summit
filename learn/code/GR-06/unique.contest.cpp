// Unique schedule, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
    }
    // [region snippet]
    vector<int> fin, it(n + 1), st;
    vector<char> seen(n + 1);
    for (int s = 1; s <= n; ++s) {
        if (seen[s]) continue;
        seen[s] = 1;
        st.push_back(s);
        while (!st.empty()) {
            int u = st.back();
            if (it[u] < (int)g[u].size()) {
                int v = g[u][it[u]++];
                if (!seen[v]) seen[v] = 1, st.push_back(v);
            } else {
                fin.push_back(u);
                st.pop_back();
            }
        }
    }
    reverse(fin.begin(), fin.end());
    vector<int> mark(n + 1, -1);
    bool ok = true;
    for (int i = 0; i + 1 < n && ok; ++i) {
        for (int v : g[fin[i]]) mark[v] = i;
        ok = mark[fin[i + 1]] == i;
    }
    // [endregion]
    puts(ok ? "YES" : "NO");
}
