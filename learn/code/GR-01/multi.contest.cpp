// Many small graphs, contest version: one global array, cleared only up to n so that a thousand tiny graphs stay cheap.
#include <bits/stdc++.h>
using namespace std;

int degree[100005];

int main() {
    int tests;
    scanf("%d", &tests);
    // [region snippet]
    while (tests--) {
        int n, m;
        scanf("%d %d", &n, &m);
        fill(degree + 1, degree + n + 1, 0);                  // clear exactly the part this graph uses
        for (int i = 0; i < m; ++i) {
            int u, v;
            scanf("%d %d", &u, &v);
            ++degree[u]; ++degree[v];
        }
        int best = 0, count = 0;
        for (int v = 1; v <= n; ++v) {
            if (degree[v] > best) { best = degree[v]; count = 1; }
            else if (degree[v] == best) ++count;
        }
        printf("%d %d\n", best, count);
    }
    // [endregion]
}
