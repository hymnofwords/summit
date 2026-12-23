// Budget burst, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    long long B;
    scanf("%d %d %lld", &n, &m, &B);
    vector<long long> tot(n + 1, 0);
    for (int i = 1; i <= n; ++i) scanf("%lld", &tot[i]);
    // [region snippet]
    vector<int> p(n + 1), sz(n + 1, 1);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    int ans = 0;
    for (int i = 1; i <= m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        a = find(a), b = find(b);
        if (a != b) {
            if (sz[a] < sz[b]) swap(a, b);
            p[b] = a, sz[a] += sz[b], tot[a] += tot[b];
        }
        if (tot[a] > B && !ans) ans = i;
    }
    // [endregion]
    printf("%d\n", ans);
}
