// Undo stack, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    // [region snippet]
    vector<int> p(n + 1), sz(n + 1, 1);
    iota(p.begin(), p.end(), 0);
    vector<pair<int, int>> hist;
    auto find = [&](int x) {
        while (p[x] != x) x = p[x];
        return x;
    };
    // [endregion]
    while (q--) {
        char op[4];
        scanf("%s", op);
        if (op[0] == 'U') {
            int a, b;
            scanf("%d %d", &a, &b);
            a = find(a), b = find(b);
            if (a == b) { hist.push_back({0, 0}); continue; }
            if (sz[a] < sz[b]) swap(a, b);
            p[b] = a, sz[a] += sz[b], hist.push_back({b, a});
        } else if (op[0] == 'Z') {
            if (hist.empty()) continue;
            auto [c, r] = hist.back();
            hist.pop_back();
            if (c) p[c] = c, sz[r] -= sz[c];
        } else {
            int a, b;
            scanf("%d %d", &a, &b);
            puts(find(a) == find(b) ? "YES" : "NO");
        }
    }
}
