// One-way streets, contest version: one pass, the surplus kept as a single array.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<int> in(n + 1, 0), out(n + 1, 0);
    // [region snippet]
    for (int i = 0; i < m; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        ++out[u]; ++in[v];
    }
    int sources = 0, sinks = 0, balanced = 0, surplus = INT_MIN;
    for (int v = 1; v <= n; ++v) {
        sources += in[v] == 0 && out[v] > 0;
        sinks += out[v] == 0 && in[v] > 0;
        balanced += in[v] == out[v] && in[v] > 0;
        surplus = max(surplus, out[v] - in[v]);
    }
    // [endregion]
    printf("%d %d %d %d\n", sources, sinks, balanced, surplus);
}
