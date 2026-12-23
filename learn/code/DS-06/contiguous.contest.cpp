// Contiguous groups, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, q;
    scanf("%d %d %d", &n, &m, &q);
    // [region snippet]
    vector<int> p(n + 1), sz(n + 1, 1), lo(n + 1), hi(n + 1);
    iota(p.begin(), p.end(), 0), iota(lo.begin(), lo.end(), 0), iota(hi.begin(), hi.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    // [endregion]
    while (m--) {
        int a, b;
        scanf("%d %d", &a, &b);
        a = find(a), b = find(b);
        if (a == b) continue;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a, sz[a] += sz[b], lo[a] = min(lo[a], lo[b]), hi[a] = max(hi[a], hi[b]);
    }
    while (q--) {
        int x;
        scanf("%d", &x);
        x = find(x);
        puts(hi[x] - lo[x] + 1 == sz[x] ? "YES" : "NO");
    }
}
