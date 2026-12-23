#include <bits/stdc++.h>
using namespace std;
// How often is a random graph with n - 1 edges a tree? Cayley: n^(n-2) trees among C(C(n,2), n-1) edge sets.
int main() {
    mt19937_64 rng(7);
    const int trials = 200000;
    printf("| nodes n | edges n - 1 | share that are trees (simulated) | share that are trees (exact) |\n|---:|---:|---:|---:|\n");
    for (int n : {4, 6, 8, 10, 12}) {
        vector<pair<int, int>> all;
        for (int a = 1; a <= n; ++a) for (int b = a + 1; b <= n; ++b) all.push_back({a, b});
        int hits = 0;
        for (int t = 0; t < trials; ++t) {
            for (int i = 0; i < n - 1; ++i) swap(all[i], all[i + rng() % (all.size() - i)]);
            vector<int> p(n + 1);
            iota(p.begin(), p.end(), 0);
            auto find = [&](int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; };
            int joined = 0;
            for (int i = 0; i < n - 1; ++i) { int a = find(all[i].first), b = find(all[i].second); if (a != b) { p[a] = b; ++joined; } }
            hits += joined == n - 1;
        }
        double logExact = (n - 2) * log((double)n) - lgamma(all.size() + 1.0) + lgamma(n * 1.0) + lgamma(all.size() - (n - 1) + 1.0);
        printf("| %d | %d | %.4f | %.4f |\n", n, n - 1, (double)hits / trials, exp(logExact));
    }
}
