#include <bits/stdc++.h>
using namespace std;
int main() {
    int T; scanf("%d", &T);
    while (T--) {
        int n, m; scanf("%d %d", &n, &m);
        vector<int> U(m), V(m);
        for (int i = 0; i < m; ++i) scanf("%d %d", &U[i], &V[i]);
        int best = -1, count = 0;
        for (int v = 1; v <= n; ++v) {
            int d = 0;
            for (int i = 0; i < m; ++i) d += (U[i] == v) + (V[i] == v);
            if (d > best) { best = d; count = 1; } else if (d == best) ++count;
        }
        printf("%d %d\n", best, count);
    }
}
