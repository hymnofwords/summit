// First shared boss, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d", &n);
    vector<int> parent(n + 1, 0), mark(n + 1, 0);
    for (int v = 2; v <= n; ++v) scanf("%d", &parent[v]);
    scanf("%d", &q);
    for (int stamp = 1; stamp <= q; ++stamp) {
        int u, v;
        scanf("%d %d", &u, &v);
        // [region snippet]
        for (int x = u; x != 0; x = parent[x]) mark[x] = stamp;
        int x = v;
        while (mark[x] != stamp) x = parent[x];
        // [endregion]
        printf("%d\n", x);
    }
}
