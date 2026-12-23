#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<pair<int, int>> e(n - 1);
    for (auto& p : e) scanf("%d %d", &p.first, &p.second);
    int best = n;
    for (int skip = 0; skip + 1 < n; ++skip) {
        vector<int> comp(n + 1);
        iota(comp.begin(), comp.end(), 0);
        for (int rep = 0; rep < n; ++rep)
            for (int i = 0; i + 1 < n; ++i)
                if (i != skip) { int m = min(comp[e[i].first], comp[e[i].second]); comp[e[i].first] = comp[e[i].second] = m; }
        int a = 0;
        for (int v = 1; v <= n; ++v) a += comp[v] == comp[1];
        best = min(best, abs(n - 2 * a));
    }
    printf("%d\n", best);
}
