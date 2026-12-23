// Fire station, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> mk(n + 1);
    for (int v = 1; v <= n; ++v) scanf("%d", &mk[v]);
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    // [region snippet]
    auto bfs = [&](int s) {
        vector<int> d(n + 1, -1), q = {s};
        d[s] = 0;
        for (size_t i = 0; i < q.size(); ++i)
            for (int v : g[q[i]])
                if (d[v] < 0) d[v] = d[q[i]] + 1, q.push_back(v);
        return d;
    };
    auto far = [&](const vector<int>& d) {                  // marked town with the largest distance
        int best = -1;
        for (int v = 1; v <= n; ++v)
            if (mk[v] && (best < 0 || d[v] > d[best])) best = v;
        return best;
    };
    int s = int(find(mk.begin() + 1, mk.end(), 1) - mk.begin());
    vector<int> da = bfs(far(bfs(s)));
    int D = da[far(da)];
    // [endregion]
    printf("%d\n", (D + 1) / 2);
}
