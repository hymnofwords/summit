// Largest spacing, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    vector<array<int, 3>> e(m);
    for (auto& [w, a, b] : e) scanf("%d %d %d", &a, &b, &w);
    // [region snippet]
    sort(e.begin(), e.end());
    vector<int> p(n + 1);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    int groups = n, ans = -1;
    for (auto& [w, a, b] : e) {
        int x = find(a), y = find(b);
        if (x == y) continue;
        if (groups == k) {
            ans = k > 1 ? w : -1;
            break;
        }
        p[x] = y, --groups;
    }
    // [endregion]
    printf("%d\n", ans);
}
