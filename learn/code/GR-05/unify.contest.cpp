// Make the cheapest network unique, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<array<int, 3>> e(m);
    for (auto& [w, a, b] : e) scanf("%d %d %d", &a, &b, &w);
    // [region snippet]
    sort(e.begin(), e.end());
    vector<int> p(n + 1);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    int raises = 0;
    for (int i = 0, j; i < m; i = j) {
        for (j = i; j < m && e[j][0] == e[i][0]; ++j) {}
        for (int k = i; k < j; ++k) raises += find(e[k][1]) != find(e[k][2]);
        for (int k = i; k < j; ++k) {
            int x = find(e[k][1]), y = find(e[k][2]);
            if (x != y) p[x] = y, --raises;
        }
    }
    // [endregion]
    printf("%d\n", raises);
}
