// Largest group of mutual friends, contest version.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

int n, m, best;
ull adj[40];

// [region snippet]
void grow(ull cand, int size) {
    best = max(best, size);
    while (cand && size + popcount(cand) > best) {          // bound: size + |cand| must still beat best
        int v = countr_zero(cand);
        cand &= cand - 1;
        grow(cand & adj[v], size + 1);
    }
}
// [endregion]

int main() {
    scanf("%d %d", &n, &m);
    while (m--) {
        int u, v;
        scanf("%d %d", &u, &v);
        --u; --v;
        adj[u] |= 1ULL << v;
        adj[v] |= 1ULL << u;
    }
    grow((1ULL << n) - 1, 0);
    printf("%d\n", best);
}
