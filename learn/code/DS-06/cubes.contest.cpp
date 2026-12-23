// Cube stacks, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    // [region snippet]
    vector<int> p(n + 1), sz(n + 1, 1), be(n + 1, 0);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) {
        if (p[x] == x) return x;
        int r = find(p[x]);
        be[x] += be[p[x]];
        return p[x] = r;
    };
    // [endregion]
    while (q--) {
        char op[4];
        int x, y;
        scanf("%s %d", op, &x);
        if (op[0] == 'M') {
            scanf("%d", &y);
            int rx = find(x), ry = find(y);
            if (rx != ry) p[rx] = ry, be[rx] = sz[ry], sz[ry] += sz[rx];
        } else {
            find(x);
            printf("%d\n", be[x]);
        }
    }
}
