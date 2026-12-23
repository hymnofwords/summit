// Best forest, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<array<long long, 3>> e(m);
    for (auto& [w, a, b] : e) scanf("%lld %lld %lld", &a, &b, &w);
    // [region snippet]
    sort(e.rbegin(), e.rend());
    vector<int> p(n + 1);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    long long total = 0;
    for (auto& [w, a, b] : e) {
        if (w <= 0) break;
        int x = find(a), y = find(b);
        if (x != y) p[x] = y, total += w;
    }
    // [endregion]
    printf("%lld\n", total);
}
