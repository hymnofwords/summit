#include <bits/stdc++.h>
using namespace std;
// Cutting 4 1 2 3 into j blocks, cost = sum of squares of block sums.
int main() {
    vector<long long> a = {4, 1, 2, 3};
    int n = 4, k = 3;
    vector<long long> prefix(n + 1, 0);
    for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + a[i];
    const long long INF = 1LL << 62;
    vector<vector<long long>> cost(k + 1, vector<long long>(n + 1, INF));
    cost[0][0] = 0;
    for (int j = 1; j <= k; ++j) for (int i = j; i <= n; ++i) for (int cut = j - 1; cut < i; ++cut)
        if (cost[j - 1][cut] < INF) cost[j][i] = min(cost[j][i], cost[j - 1][cut] + (prefix[i] - prefix[cut]) * (prefix[i] - prefix[cut]));
    printf("numbers: 4 1 2 3, prefix sums: 0 4 5 7 10\n\ncost[j][i] = smallest cost of cutting the first i numbers into exactly j blocks (- = impossible)\n\n| j \\ i | 1 | 2 | 3 | 4 |\n|---:|---:|---:|---:|---:|\n");
    for (int j = 1; j <= k; ++j) {
        printf("| %d |", j);
        for (int i = 1; i <= n; ++i) printf(" %s |", cost[j][i] >= INF ? "-" : to_string(cost[j][i]).c_str());
        printf("\n");
    }
    printf("\nExample cell cost[2][4]: last block 3 -> cost[1][3] + 3^2 = 49 + 9 = 58; last block 2 3 -> cost[1][2] + 5^2 = 25 + 25 = 50; last block 1 2 3 -> cost[1][1] + 6^2 = 16 + 36 = 52. The smallest is %lld.\n", cost[2][4]);
    printf("With 3 blocks the answer is cost[3][4] = %lld.\n", cost[3][4]);
}
