// Sum over all pairs, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<array<long long, 3>> e(m);
    for (auto& [w, a, b] : e) scanf("%lld %lld %lld", &a, &b, &w);
    // [region snippet]
    sort(e.begin(), e.end());
    vector<int> p(n + 1);
    vector<long long> sz(n + 1, 1);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    long long total = 0;
    for (auto& [w, a, b] : e) {
        int x = find(a), y = find(b);
        if (x == y) continue;
        total += w * sz[x] * sz[y];
        p[x] = y, sz[y] += sz[x];
    }
    // [endregion]
    printf("%lld\n", total);
}
