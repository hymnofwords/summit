// Narrowest bridge, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<array<long long, 3>> e(m);
    for (auto& r : e) scanf("%lld %lld %lld", &r[1], &r[2], &r[0]);
    // [region snippet]
    sort(e.rbegin(), e.rend());
    vector<int> p(n + 1);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    long long ans = -1;
    for (auto& r : e) {
        p[find(r[1])] = find(r[2]);
        if (find(1) == find(n)) { ans = r[0]; break; }
    }
    // [endregion]
    printf("%lld\n", ans);
}
