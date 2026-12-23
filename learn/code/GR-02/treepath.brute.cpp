#include <bits/stdc++.h>
using namespace std;
int n; vector<vector<int>> a; vector<int> cur, found;
bool go(int u, int from, int target) {
    cur.push_back(u);
    if (u == target) { found = cur; return true; }
    for (int w = 1; w <= n; ++w) if (a[u][w] && w != from && go(w, u, target)) return true;
    cur.pop_back(); return false;
}
int main() {
    int q; scanf("%d %d", &n, &q);
    a.assign(n + 1, vector<int>(n + 1, 0));
    for (int i = 0; i < n - 1; ++i) { int x, y; scanf("%d %d", &x, &y); a[x][y] = a[y][x] = 1; }
    while (q--) {
        int u, v; scanf("%d %d", &u, &v);
        cur.clear(); found.clear(); go(u, 0, v);
        for (size_t i = 0; i < found.size(); ++i) printf("%d%c", found[i], i + 1 < found.size() ? ' ' : '\n');
    }
}
