// Peak crew, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<int>> g(n + 1);
    vector<int> deg(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
        ++deg[b];
    }
    // [region snippet]
    vector<int> wave, next;
    for (int v = 1; v <= n; ++v)
        if (!deg[v]) wave.push_back(v);
    int widest = 0;
    while (!wave.empty()) {
        widest = max(widest, (int)wave.size());
        next.clear();
        for (int u : wave)
            for (int v : g[u])
                if (--deg[v] == 0) next.push_back(v);
        swap(wave, next);
    }
    // [endregion]
    printf("%d\n", widest);
}
