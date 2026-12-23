#include <bits/stdc++.h>
using namespace std;
// How big are the three classic sets in a random tree? n = 2000 towns, 200 trees per row.
// Independent set (no two joined), vertex cover is the rest of it, dominating set (every town lit), maximum matching (greedy from the leaves).
int main() {
    mt19937_64 rng(20270502);
    printf("| how a new town joins | largest independent set (share of n) | fewest lamps (share of n) | largest matching (share of n) | independent set + matching = n? |\n|:---|---:|---:|---:|:---|\n");
    const char* names[] = {"any earlier town", "one of the last 3 towns", "town 1 half of the time, else any"};
    for (int mode = 0; mode < 3; ++mode) {
        int n = 2000, trials = 200;
        double si = 0, sl = 0, sm = 0;
        int konig = 0;
        for (int t = 0; t < trials; ++t) {
            vector<vector<int>> g(n);
            for (int i = 1; i < n; ++i) {
                int p;
                if (mode == 0) p = rng() % i;
                else if (mode == 1) p = max(0, i - 1 - (int)(rng() % 3));
                else p = (rng() % 2) ? 0 : (int)(rng() % i);
                g[i].push_back(p), g[p].push_back(i);
            }
            vector<int> par(n, -1), ord = {0};
            for (size_t i = 0; i < ord.size(); ++i)
                for (int v : g[ord[i]])
                    if (v != par[ord[i]]) par[v] = ord[i], ord.push_back(v);
            // independent set (unit weights)
            vector<int> in(n, 1), out(n, 0);
            // matching: free[v] = v still unmatched
            vector<char> used(n, 0);
            int match = 0;
            // lamps
            const long long INF = 1e9;
            vector<long long> A(n), B(n), C(n);
            for (int i = n - 1; i >= 0; --i) {
                int v = ord[i];
                long long a = 1, c = 0, s = 0, e = INF;
                bool kid = false;
                for (int u : g[v]) {
                    if (u == par[v]) continue;
                    kid = true;
                    in[v] += out[u];
                    out[v] += max(in[u], out[u]);
                    a += min({A[u], B[u], C[u]});
                    c += B[u];
                    long long m = min(A[u], B[u]);
                    s += m;
                    e = min(e, A[u] - m);
                    if (!used[u] && !used[v]) used[u] = used[v] = 1, ++match;
                }
                A[v] = min(a, INF), C[v] = min(c, INF), B[v] = kid ? min(s + e, INF) : INF;
            }
            int is = max(in[0], out[0]);
            si += (double)is / n;
            sl += (double)min(A[0], B[0]) / n;
            sm += (double)match / n;
            konig += (is + match == n);
        }
        printf("| %s | %.3f | %.3f | %.3f | %d of %d trees |\n", names[mode], si / trials, sl / trials, sm / trials, konig, trials);
    }
}
