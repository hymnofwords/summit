#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<int> U(m), V(m), W(m);
    for (int i = 0; i < m; ++i) scanf("%d %d %d", &U[i], &V[i], &W[i]);
    int pairs = 0; long long total = 0;
    for (int a = 1; a <= n; ++a) for (int b = a + 1; b <= n; ++b) {
        int best = 0;
        for (int i = 0; i < m; ++i) if ((U[i] == a && V[i] == b) || (U[i] == b && V[i] == a)) best = best ? min(best, W[i]) : W[i];
        if (best) { ++pairs; total += best; }
    }
    printf("%d %lld\n", pairs, total);
}
