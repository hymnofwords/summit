#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    set<pair<int, int>> e;
    for (int i = 0; i < m; ++i) { int u, v; scanf("%d %d", &u, &v); e.insert({min(u, v), max(u, v)}); }
    long long t = 0;
    for (int a = 1; a <= n; ++a) for (int b = a + 1; b <= n; ++b) for (int c = b + 1; c <= n; ++c)
        t += e.count({a, b}) && e.count({a, c}) && e.count({b, c});
    printf("%lld\n", t);
}
