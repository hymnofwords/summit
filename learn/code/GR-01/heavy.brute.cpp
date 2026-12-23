#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<int> U(m), V(m), W(m);
    for (int i = 0; i < m; ++i) scanf("%d %d %d", &U[i], &V[i], &W[i]);
    for (int v = 1; v <= n; ++v) {
        long long total = 0; int bw = 0, bt = 0;
        for (int i = 0; i < m; ++i) {
            int other = U[i] == v ? V[i] : V[i] == v ? U[i] : 0;
            if (!other) continue;
            total += W[i];
            if (W[i] > bw || (W[i] == bw && other < bt)) { bw = W[i]; bt = other; }
        }
        printf("%lld %d\n", total, bt);
    }
}
