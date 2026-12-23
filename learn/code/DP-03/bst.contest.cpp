// Shelf of files, contest version: the same table with Knuth's speed-up (the best root of l..r lies between the best roots of l..r-1 and l+1..r).
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> w(n), p(n + 1, 0);
    for (int i = 0; i < n; ++i) { scanf("%lld", &w[i]); p[i + 1] = p[i] + w[i]; }
    // [region snippet]
    vector<vector<long long>> f(n + 2, vector<long long>(n + 2, 0));   // f[l][r + 1] for keys l..r
    vector<vector<int>> opt(n + 2, vector<int>(n + 2, 0));            // opt[l][r + 1] = best root
    for (int l = 0; l < n; ++l) { f[l][l + 1] = w[l]; opt[l][l + 1] = l; }
    for (int len = 2; len <= n; ++len)
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            long long best = LLONG_MAX;
            int arg = l;
            for (int root = opt[l][r]; root <= opt[l + 1][r + 1]; ++root) {
                long long v = f[l][root] + f[root + 1][r + 1];
                if (v < best) best = v, arg = root;
            }
            f[l][r + 1] = best + p[r + 1] - p[l];
            opt[l][r + 1] = arg;
        }
    // [endregion]
    printf("%lld\n", f[0][n]);
}
