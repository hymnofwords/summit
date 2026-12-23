#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<int> U(m), V(m);
    for (int i = 0; i < m; ++i) scanf("%d %d", &U[i], &V[i]);
    int sources = 0, sinks = 0, balanced = 0, surplus = -1000000;
    for (int v = 1; v <= n; ++v) {
        int in = 0, out = 0;
        for (int i = 0; i < m; ++i) { out += U[i] == v; in += V[i] == v; }
        if (in == 0 && out > 0) ++sources;
        if (out == 0 && in > 0) ++sinks;
        if (in == out && in > 0) ++balanced;
        surplus = max(surplus, out - in);
    }
    printf("%d %d %d %d\n", sources, sinks, balanced, surplus);
}
