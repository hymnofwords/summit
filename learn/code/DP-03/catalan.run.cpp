#include <bits/stdc++.h>
using namespace std;
// Number of parse trees of a^n under S -> S S | a, counted by the table (exact, no modulus), against the Catalan numbers.
int main() {
    printf("| n | trees by the table | Catalan(n-1) | table cells filled | splits tried |\n|---:|---:|---:|---:|---:|\n");
    for (int n = 1; n <= 15; n += (n < 8 ? 1 : 3)) {
        vector<vector<unsigned long long>> f(n, vector<unsigned long long>(n, 0));
        long long cells = 0, splits = 0;
        for (int i = 0; i < n; ++i) f[i][i] = 1, ++cells;
        for (int len = 2; len <= n; ++len)
            for (int l = 0; l + len <= n; ++l) {
                int r = l + len - 1;
                ++cells;
                for (int k = l; k < r; ++k) { ++splits; f[l][r] += f[l][k] * f[k + 1][r]; }
            }
        unsigned long long cat = 1;
        for (int i = 0; i < n - 1; ++i) cat = cat * 2 * (2 * i + 1) / (i + 2);
        printf("| %d | %llu | %llu | %lld | %lld |\n", n, f[0][n - 1], cat, cells, splits);
    }
}
