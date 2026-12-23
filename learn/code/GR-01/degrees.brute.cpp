#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<int> U(m), V(m);
    for (int i = 0; i < m; ++i) scanf("%d %d", &U[i], &V[i]);
    int loops = 0, extra = 0, maxDegree = 0, isolated = 0;
    for (int i = 0; i < m; ++i) {
        if (U[i] == V[i]) { ++loops; continue; }
        for (int j = 0; j < i; ++j)                  // an earlier copy of the same pair makes this one extra
            if (U[j] != V[j] && min(U[i], V[i]) == min(U[j], V[j]) && max(U[i], V[i]) == max(U[j], V[j])) { ++extra; break; }
    }
    for (int v = 1; v <= n; ++v) {
        int d = 0;
        for (int i = 0; i < m; ++i) d += (U[i] == v) + (V[i] == v);
        maxDegree = max(maxDegree, d);
        isolated += d == 0;
    }
    printf("%d %d %d %d\n", loops, extra, maxDegree, isolated);
}
