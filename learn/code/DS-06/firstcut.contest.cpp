// First cut, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<array<int, 2>> e(m);
    for (auto& r : e) scanf("%d %d", &r[0], &r[1]);
    vector<int> ord(m);
    for (int& p : ord) scanf("%d", &p);
    // [region snippet]
    vector<int> p(n + 1);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    int ans = 0;
    for (int j = m; j >= 1 && !ans; --j) {
        p[find(e[ord[j - 1] - 1][0])] = find(e[ord[j - 1] - 1][1]);
        if (find(1) == find(n)) ans = j;
    }
    // [endregion]
    printf("%d\n", ans);
}
