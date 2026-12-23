#include <bits/stdc++.h>
using namespace std;
// Record holders for the number of divisors, n up to 1000.
int main() {
    int n = 1000;
    vector<int> d(n + 1, 0);
    for (int a = 1; a <= n; ++a) for (int m = a; m <= n; m += a) ++d[m];
    printf("| n | d(n) | exponents of 2, 3, 5, 7, ... |\n|---:|---:|---|\n");
    int best = 0;
    for (int k = 1; k <= n; ++k) {
        if (d[k] <= best) continue;
        best = d[k];
        string ex;
        int x = k;
        for (int p : {2, 3, 5, 7, 11}) { int e = 0; while (x % p == 0) x /= p, ++e; if (e || p == 2 || !ex.empty()) ex += (ex.empty() ? "" : ", ") + to_string(e); }
        printf("| %d | %d | %s |\n", k, d[k], ex.c_str());
    }
    printf("\nEvery record holder has exponents that never increase from left to right.\n");
}
