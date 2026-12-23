// Borůvka by the book, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<array<int, 3>> r(m);
    for (auto& [a, b, w] : r) scanf("%d %d %d", &a, &b, &w);
    // [region snippet]
    vector<int> p(n + 1);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    int groups = n, rounds = 0;
    long long cost = 0;
    bool stuck = false;
    while (groups > 1 && !stuck) {
        vector<int> best(n + 1, -1);
        for (int i = 0; i < m; ++i) {
            int x = find(r[i][0]), y = find(r[i][1]);
            if (x == y) continue;
            for (int g : {x, y})
                if (best[g] < 0 || r[i][2] < r[best[g]][2]) best[g] = i;
        }
        stuck = true;
        for (int g = 1; g <= n; ++g)
            if (best[g] >= 0) {
                int x = find(r[best[g]][0]), y = find(r[best[g]][1]);
                if (x != y) p[x] = y, --groups, cost += r[best[g]][2], stuck = false;
            }
        if (!stuck) ++rounds;
    }
    // [endregion]
    if (groups > 1) puts("-1");
    else printf("%d %lld\n", rounds, cost);
}
