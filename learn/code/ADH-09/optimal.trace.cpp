#include <bits/stdc++.h>
using namespace std;

// Exact minimum number of drops for k phones and n floors, by trying every first floor (a small DP).
int main() {
    printf("### Floors settled by t drops and k phones\n\n");
    printf("| drops t | k = 1 | k = 2 | k = 3 | no limit (2^t - 1) |\n|---:|---:|---:|---:|---:|\n");
    vector<long long> prev(4, 0);
    for (int t = 1; t <= 14; ++t) {
        vector<long long> row(4, 0);
        for (int k = 1; k <= 3; ++k) row[k] = prev[k - 1] + prev[k] + 1;
        printf("| %d | %lld | %lld | %lld | %lld |\n", t, row[1], row[2], row[3], (1LL << t) - 1);
        prev = row;
    }
    printf("\n### Exact best worst case against the information bound\n\n");
    printf("| floors n | information bound ceil(log2(n+1)) | two phones, exact | three phones, exact |\n|---:|---:|---:|---:|\n");
    const int N = 1000;
    // [region minimax]
    vector<vector<int>> best(4, vector<int>(N + 1, 1000000));
    best[1][0] = best[2][0] = best[3][0] = 0;
    for (int n = 1; n <= N; ++n) best[1][n] = n;
    for (int k = 2; k <= 3; ++k)
        for (int n = 1; n <= N; ++n)
            for (int x = 1; x <= n; ++x)                     // drop at floor x of n unknown floors
                best[k][n] = min(best[k][n], 1 + max(best[k - 1][x - 1], best[k][n - x]));
    // [endregion]
    for (int n : {7, 15, 100, 1000}) {
        int bound = 0;
        while ((1 << bound) < n + 1) ++bound;
        printf("| %d | %d | %d | %d |\n", n, bound, best[2][n], best[3][n]);
    }
    printf("\n### Guessing with only \"is it x?\"\n\n| candidates n | information bound | best possible |\n|---:|---:|---:|\n");
    vector<int> g(21, 0);
    for (int n = 2; n <= 20; ++n) g[n] = 1 + g[n - 1];       // the reply "no" leaves n - 1
    for (int n : {4, 8, 20}) {
        int bound = 0;
        while ((1 << bound) < n) ++bound;
        printf("| %d | %d | %d |\n", n, bound, g[n]);
    }
}
