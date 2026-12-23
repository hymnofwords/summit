// Mass merge, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    // [region snippet]
    vector<int> p(n + 1), sz(n + 1, 1);
    iota(p.begin(), p.end(), 0);
    auto find = [&](int x) {
        while (p[x] != x) x = p[x] = p[p[x]];
        return x;
    };
    int groups = n, wasted = 0;
    while (m--) {
        int a, b;
        scanf("%d %d", &a, &b);
        a = find(a), b = find(b);
        if (a == b) { ++wasted; continue; }
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a, sz[a] += sz[b], --groups;
    }
    // [endregion]
    printf("%d %d\n", groups, wasted);
}
