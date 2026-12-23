#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; scanf("%d", &n);
    vector<int> p(n + 1, 0);
    for (int i = 2; i <= n; ++i) scanf("%d", &p[i]);
    vector<int> d(n + 1, 0);
    for (int v = 1; v <= n; ++v) { int x = v; while (x != 1) { x = p[x]; ++d[v]; } }
    int leaves = 0, height = 0, width = 0;
    for (int v = 1; v <= n; ++v) {
        bool leaf = true;
        for (int u = 2; u <= n; ++u) if (p[u] == v) leaf = false;
        leaves += leaf; height = max(height, d[v]);
        int same = 0; for (int u = 1; u <= n; ++u) same += d[u] == d[v];
        width = max(width, same);
    }
    printf("%d %d %d\n", leaves, height, width);
}
