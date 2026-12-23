#include <bits/stdc++.h>
using namespace std;
// Why two passes? One pass from town 1 finds the longest path only when town 1 is already an end of it.
// Random trees with n = 1000 towns; town i joins an earlier town chosen in the way named in the first column.
int main() {
    mt19937_64 rng(20270501);
    printf("| how a new town joins | diameter (average) | farthest from town 1 (average) | trees where one pass from town 1 already gives the diameter | trees where two passes give it |\n|:---|---:|---:|---:|---:|\n");
    const char* names[] = {"any earlier town", "one of the last 3 towns", "town 1 half of the time, else any", "one of the last 30 towns"};
    for (int mode = 0; mode < 4; ++mode) {
        int n = 1000, trials = 300;
        double diam = 0, far1 = 0;
        int oneOk = 0, twoOk = 0;
        for (int t = 0; t < trials; ++t) {
            vector<vector<int>> g(n);
            for (int i = 1; i < n; ++i) {
                int p;
                if (mode == 0) p = rng() % i;
                else if (mode == 1) p = max(0, i - 1 - (int)(rng() % 3));
                else if (mode == 2) p = (rng() % 2) ? 0 : (int)(rng() % i);
                else p = max(0, i - 1 - (int)(rng() % 30));
                g[i].push_back(p), g[p].push_back(i);
            }
            auto bfs = [&](int s) {
                vector<int> d(n, -1), q = {s};
                d[s] = 0;
                for (size_t i = 0; i < q.size(); ++i)
                    for (int v : g[q[i]])
                        if (d[v] < 0) d[v] = d[q[i]] + 1, q.push_back(v);
                return d;
            };
            auto d0 = bfs(0);
            int a = int(max_element(d0.begin(), d0.end()) - d0.begin());
            auto da = bfs(a);
            int D = *max_element(da.begin(), da.end());
            // true diameter by trying every start (n = 1000, fine for a table)
            int truth = 0;
            for (int s = 0; s < n; s += 1) {
                auto d = bfs(s);
                truth = max(truth, *max_element(d.begin(), d.end()));
            }
            diam += truth;
            far1 += d0[a];
            oneOk += d0[a] == truth;
            twoOk += D == truth;
        }
        printf("| %s | %.1f | %.1f | %.1f%% | %.1f%% |\n", names[mode], diam / trials, far1 / trials, 100.0 * oneOk / trials, 100.0 * twoOk / trials);
    }
}
