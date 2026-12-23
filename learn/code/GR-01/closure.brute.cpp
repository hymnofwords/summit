#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m, q;
    scanf("%d %d %d", &n, &m, &q);
    vector<vector<int>> adj(n);
    for (int i = 0; i < m; ++i) { int u, v; scanf("%d %d", &u, &v); adj[u - 1].push_back(v - 1); }
    for (int i = 0; i < q; ++i) {
        int a, b; scanf("%d %d", &a, &b); --a; --b;
        vector<char> seen(n, 0); vector<int> st = {a}; seen[a] = 1;
        while (!st.empty()) { int v = st.back(); st.pop_back(); for (int w : adj[v]) if (!seen[w]) { seen[w] = 1; st.push_back(w); } }
        puts(seen[b] ? "YES" : "NO");
    }
}
