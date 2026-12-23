// Power stations, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<array<long long, 3>> e;
    for (int v = 1; v <= n; ++v) {
        long long c;
        scanf("%lld", &c);
        e.push_back({c, 0, v});
    }
    for (int i = 0; i < m; ++i) {
        long long a, b, w;
        scanf("%lld %lld %lld", &a, &b, &w);
        e.push_back({w, a, b});
    }
    // [region snippet]
    sort(e.begin(), e.end());
    vector<int> p(n + 1);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    long long total = 0;
    for (auto& [w, a, b] : e) {
        int x = find(a), y = find(b);
        if (x != y) p[x] = y, total += w;
    }
    // [endregion]
    printf("%lld\n", total);
}
