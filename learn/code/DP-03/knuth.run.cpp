#include <bits/stdc++.h>
using namespace std;
// Count the root choices tried by the plain table and by the table with Knuth's bounds, on random weights.
int main() {
    printf("| keys | root choices, plain | root choices, Knuth bounds | same answer |\n|---:|---:|---:|:---:|\n");
    for (int n : {100, 400, 1000, 2000}) {
        mt19937_64 rng(n * 7919);
        vector<long long> w(n), p(n + 1, 0);
        for (int i = 0; i < n; ++i) { w[i] = 1 + rng() % 1000; p[i + 1] = p[i] + w[i]; }
        vector<vector<long long>> f(n + 2, vector<long long>(n + 2, 0)), g(n + 2, vector<long long>(n + 2, 0));
        vector<vector<int>> opt(n + 2, vector<int>(n + 2, 0));
        long long plain = 0, knuth = 0;
        for (int len = 1; len <= n; ++len)
            for (int l = 0; l + len <= n; ++l) {
                int r = l + len - 1;
                long long best = LLONG_MAX;
                for (int root = l; root <= r; ++root) { ++plain; best = min(best, f[l][root] + f[root + 1][r + 1]); }
                f[l][r + 1] = best + p[r + 1] - p[l];
            }
        for (int l = 0; l < n; ++l) { g[l][l + 1] = w[l]; opt[l][l + 1] = l; }
        for (int len = 2; len <= n; ++len)
            for (int l = 0; l + len <= n; ++l) {
                int r = l + len - 1, arg = l;
                long long best = LLONG_MAX;
                for (int root = opt[l][r]; root <= opt[l + 1][r + 1]; ++root) {
                    ++knuth;
                    long long v = g[l][root] + g[root + 1][r + 1];
                    if (v < best) best = v, arg = root;
                }
                g[l][r + 1] = best + p[r + 1] - p[l];
                opt[l][r + 1] = arg;
            }
        printf("| %d | %lld | %lld | %s |\n", n, plain, knuth + n, f[0][n] == g[0][n] ? "yes" : "NO");
    }
}
