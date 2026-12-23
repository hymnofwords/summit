// Islands with free bridges, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    vector<int> p(n + 1);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    int groups = n;
    for (int i = 0; i < k; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        a = find(a), b = find(b);
        if (a != b) p[a] = b, --groups;
    }
    vector<array<long long, 3>> e(m);
    for (auto& [w, a, b] : e) scanf("%lld %lld %lld", &a, &b, &w);
    // [region snippet]
    sort(e.begin(), e.end());
    int cnt = 0;
    long long cost = 0;
    for (auto& [w, a, b] : e) {
        int x = find(a), y = find(b);
        if (x != y) p[x] = y, --groups, ++cnt, cost += w;
    }
    // [endregion]
    if (groups > 1) puts("-1");
    else printf("%d %lld\n", cnt, cost);
}
