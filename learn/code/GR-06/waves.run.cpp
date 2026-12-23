#include <bits/stdc++.h>
using namespace std;
// How many rounds and how wide? Random DAGs with n = 2000 tasks; each requirement joins two random tasks, from the earlier to the later in a hidden order.
int main() {
    mt19937_64 rng(20270410);
    printf("| requirements per task (m / n) | rounds (average) | widest round (average) | share of tasks with no requirement |\n|---:|---:|---:|---:|\n");
    for (double ratio : {0.5, 1.0, 2.0, 4.0, 8.0}) {
        int n = 2000, m = (int)(ratio * n), trials = 200;
        double rounds = 0, widest = 0, sources = 0;
        for (int t = 0; t < trials; ++t) {
            vector<vector<int>> after(n);
            vector<int> waiting(n, 0);
            for (int i = 0; i < m; ++i) {
                int a = rng() % n, b = rng() % n;
                if (a == b) continue;
                if (a > b) swap(a, b);
                after[a].push_back(b);
                ++waiting[b];
            }
            vector<int> cur;
            for (int v = 0; v < n; ++v)
                if (!waiting[v]) cur.push_back(v);
            sources += (double)cur.size() / n;
            int r = 0, w = 0;
            while (!cur.empty()) {
                ++r;
                w = max(w, (int)cur.size());
                vector<int> nxt;
                for (int u : cur)
                    for (int v : after[u])
                        if (--waiting[v] == 0) nxt.push_back(v);
                cur = nxt;
            }
            rounds += r;
            widest += w;
        }
        printf("| %.1f | %.1f | %.1f | %.1f%% |\n", ratio, rounds / trials, widest / trials, 100 * sources / trials);
    }
}
