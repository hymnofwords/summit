// Lamps, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    // [region snippet]
    const long long INF = 1e9;
    vector<int> par(n + 1, 0), ord = {1};
    for (size_t i = 0; i < ord.size(); ++i)
        for (int v : g[ord[i]])
            if (v != par[ord[i]]) par[v] = ord[i], ord.push_back(v);
    vector<long long> A(n + 1), B(n + 1), C(n + 1);         // A: lamp here, B: lit from below, C: needs the parent's lamp
    for (int i = n - 1; i >= 0; --i) {
        int v = ord[i];
        long long a = 1, c = 0, s = 0, e = INF;
        bool kid = false;
        for (int u : g[v]) {
            if (u == par[v]) continue;
            kid = true;
            a += min({A[u], B[u], C[u]});
            c += B[u];
            long long m = min(A[u], B[u]);
            s += m;
            e = min(e, A[u] - m);
        }
        A[v] = min(a, INF), C[v] = min(c, INF), B[v] = kid ? min(s + e, INF) : INF;
    }
    // [endregion]
    printf("%lld\n", min(A[1], B[1]));
}
