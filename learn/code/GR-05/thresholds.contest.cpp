// Groups at a threshold, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, q;
    scanf("%d %d %d", &n, &m, &q);
    vector<array<int, 3>> e(m);
    for (auto& [w, a, b] : e) scanf("%d %d %d", &a, &b, &w);
    // [region snippet]
    sort(e.begin(), e.end());
    vector<int> p(n + 1), cost;
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    for (auto& [w, a, b] : e) {
        int x = find(a), y = find(b);
        if (x != y) p[x] = y, cost.push_back(w);
    }
    // [endregion]
    for (int i = 0; i < q; ++i) {
        int t;
        scanf("%d", &t);
        printf("%d%c", n - (int)(upper_bound(cost.begin(), cost.end(), t) - cost.begin()), i + 1 < q ? ' ' : '\n');
    }
    if (q == 0) puts("");
}
