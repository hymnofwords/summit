#include <bits/stdc++.h>
using namespace std;
// Random requirements between random pairs of 1000 tasks, in either direction: when does a cycle appear, and how many tasks end up blocked?
int main() {
    mt19937_64 rng(20270412);
    printf("| requirements per task (m / n) | graphs with no cycle | tasks blocked (average) | share of tasks blocked |\n|---:|---:|---:|---:|\n");
    for (double ratio : {0.2, 0.5, 0.8, 1.0, 1.5, 3.0}) {
        int n = 1000, m = (int)(ratio * n), trials = 400, acyclic = 0;
        double blockedSum = 0;
        for (int t = 0; t < trials; ++t) {
            vector<vector<int>> after(n);
            vector<int> waiting(n, 0);
            for (int i = 0; i < m; ++i) {
                int a = rng() % n, b = rng() % n;
                after[a].push_back(b);
                ++waiting[b];
            }
            vector<int> q;
            for (int v = 0; v < n; ++v)
                if (!waiting[v]) q.push_back(v);
            for (size_t i = 0; i < q.size(); ++i)
                for (int v : after[q[i]])
                    if (--waiting[v] == 0) q.push_back(v);
            acyclic += (int)q.size() == n;
            blockedSum += n - (int)q.size();
        }
        printf("| %.1f | %.1f%% | %.1f | %.1f%% |\n", ratio, 100.0 * acyclic / trials, blockedSum / trials, 100.0 * blockedSum / trials / n);
    }
}
