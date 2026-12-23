#include <bits/stdc++.h>
using namespace std;
// What share of all pairs of towns are a multiple of 3 roads apart? Counted with the merge of three counters per town.
// n = 2000 towns; special shapes first, then random trees (200 per row).
long long countThirds(int n, const vector<vector<int>>& g) {
    vector<int> par(n, -1), ord = {0};
    for (size_t i = 0; i < ord.size(); ++i)
        for (int v : g[ord[i]])
            if (v != par[ord[i]]) par[v] = ord[i], ord.push_back(v);
    vector<array<long long, 3>> c(n, array<long long, 3>{1, 0, 0});
    long long ans = 0;
    for (int i = n - 1; i > 0; --i) {
        int u = ord[i], v = par[u];
        array<long long, 3> s = {c[u][2], c[u][0], c[u][1]};
        for (int r = 0; r < 3; ++r) ans += c[v][r] * s[(3 - r) % 3];
        for (int r = 0; r < 3; ++r) c[v][r] += s[r];
    }
    return ans;
}
int main() {
    mt19937_64 rng(20270503);
    int n = 2000;
    double all = (double)n * (n - 1) / 2;
    printf("| shape | pairs a multiple of 3 apart | share of all pairs |\n|:---|---:|---:|\n");
    auto row = [&](const char* name, const vector<vector<int>>& g) {
        long long c = countThirds(n, g);
        printf("| %s | %lld | %.1f%% |\n", name, c, 100.0 * c / all);
    };
    vector<vector<int>> g(n);
    for (int i = 1; i < n; ++i) g[i].push_back(i - 1), g[i - 1].push_back(i);
    row("one long chain", g);
    g.assign(n, {});
    for (int i = 1; i < n; ++i) g[i].push_back(0), g[0].push_back(i);
    row("star (every town joined to town 1)", g);
    g.assign(n, {});
    for (int i = 1; i < n; ++i) g[i].push_back((i - 1) / 2), g[(i - 1) / 2].push_back(i);
    row("complete binary tree", g);
    for (int mode = 0; mode < 2; ++mode) {
        double share = 0;
        long long total = 0;
        int trials = 200;
        for (int t = 0; t < trials; ++t) {
            g.assign(n, {});
            for (int i = 1; i < n; ++i) {
                int p = mode == 0 ? (int)(rng() % i) : max(0, i - 1 - (int)(rng() % 3));
                g[i].push_back(p), g[p].push_back(i);
            }
            long long c = countThirds(n, g);
            total += c;
            share += c / all;
        }
        printf("| random tree, new town joins %s (average of %d) | %lld | %.1f%% |\n", mode == 0 ? "any earlier town" : "one of the last 3 towns", trials, total / trials, 100 * share / trials);
    }
}
