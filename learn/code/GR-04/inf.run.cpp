#include <bits/stdc++.h>
using namespace std;
// Floyd-Warshall with three ways to write "no route yet". Random graphs of 7 towns, roads of cost -3..9, no negative cycle.
// Count the town pairs whose answer is wrong, over all graphs.
//  1: INF = 2*10^9 in 32-bit int, no guard (the sum of two INF wraps around to a negative number, as it does on a real machine)
//  2: INF = 10^18 in 64-bit, no guard, so INF plus a negative cost gives INF - 3, which is not equal to INF
//  3: INF = 10^18, skip a pair when either side is INF
int main() {
    mt19937_64 rng(21);
    const int n = 7; const long long BIG = 1000000000000000000LL;
    long long bad1 = 0, bad2 = 0, bad3 = 0, pairs = 0; int graphs = 5000;
    auto add32 = [](int a, int b) { return (int)((unsigned)a + (unsigned)b); };
    for (int t = 0; t < graphs; ++t) {
        vector<int> p(n); for (auto& x : p) x = (int)(rng() % 13) - 6;
        vector<vector<long long>> ref(n, vector<long long>(n, BIG));
        vector<vector<int>> d1(n, vector<int>(n, 2000000000));
        vector<vector<long long>> d2 = ref, d3 = ref;
        for (int i = 0; i < n; ++i) ref[i][i] = d1[i][i] = d2[i][i] = d3[i][i] = 0;
        int m = 4 + rng() % 8;
        for (int e = 0; e < m; ++e) {
            int a = rng() % n, b = rng() % n; if (a == b) continue;
            long long c = (long long)(rng() % 7) + p[a] - p[b];
            ref[a][b] = min(ref[a][b], c); d1[a][b] = (int)min<long long>(d1[a][b], c); d2[a][b] = min(d2[a][b], c); d3[a][b] = min(d3[a][b], c);
        }
        vector<vector<long long>> truth = ref;
        for (int k = 0; k < n; ++k) for (int i = 0; i < n; ++i) { if (truth[i][k] >= BIG) continue; for (int j = 0; j < n; ++j) if (truth[k][j] < BIG) truth[i][j] = min(truth[i][j], truth[i][k] + truth[k][j]); }
        for (int k = 0; k < n; ++k) for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) {
            d1[i][j] = min(d1[i][j], add32(d1[i][k], d1[k][j]));
            d2[i][j] = min(d2[i][j], d2[i][k] + d2[k][j]);
            if (d3[i][k] < BIG && d3[k][j] < BIG) d3[i][j] = min(d3[i][j], d3[i][k] + d3[k][j]);
        }
        for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) {
            ++pairs;
            long long t1 = d1[i][j] == 2000000000 ? BIG : d1[i][j];
            bad1 += t1 != truth[i][j];
            long long t2 = d2[i][j];                       // the usual test is d == INF, so INF - 3 counts as a real route
            bad2 += t2 != truth[i][j];
            bad3 += d3[i][j] != truth[i][j];
        }
    }
    printf("| way to write \"no route\" | town pairs checked | wrong answers |\n|:---|---:|---:|\n");
    printf("| INF = 2 * 10^9 in 32-bit int, no guard | %lld | %lld |\n", pairs, bad1);
    printf("| INF = 10^18 in 64-bit, no guard | %lld | %lld |\n", pairs, bad2);
    printf("| INF = 10^18 in 64-bit, skip pairs with an INF side | %lld | %lld |\n", pairs, bad3);
}
