#include <bits/stdc++.h>
using namespace std;
// Weights 4 2 6 3 (keys 1..4). Plain table with every root tried, and the best roots.
int main() {
    vector<long long> w = {4, 2, 6, 3};
    int n = 4;
    vector<long long> pre(n + 1, 0);
    for (int i = 0; i < n; ++i) pre[i + 1] = pre[i] + w[i];
    vector<vector<long long>> cost(n + 2, vector<long long>(n + 2, 0));
    vector<vector<int>> rootOf(n + 2, vector<int>(n + 2, 0));
    printf("Key weights: key 1 = 4, key 2 = 2, key 3 = 6, key 4 = 3. cost(l..r) = least total lookup cost of a tree on keys l..r.\n\n");
    printf("| keys | root tried | cost left + cost right | + total weight | total |\n|:---:|:---:|:---:|:---:|:---:|\n");
    for (int len = 1; len <= n; ++len)
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            long long best = LLONG_MAX; int arg = l;
            for (int root = l; root <= r; ++root) {
                long long v = cost[l][root] + cost[root + 1][r + 1];
                printf("| %d..%d | %d | %lld + %lld = %lld | %lld | %lld |\n", l + 1, r + 1, root + 1, cost[l][root], cost[root + 1][r + 1], v, pre[r + 1] - pre[l], v + pre[r + 1] - pre[l]);
                if (v < best) best = v, arg = root;
            }
            cost[l][r + 1] = best + pre[r + 1] - pre[l];
            rootOf[l][r + 1] = arg;
        }
    printf("\nBest total: %lld. Best roots by range:\n\n| keys | best root |\n|:---:|:---:|\n", cost[0][n]);
    for (int len = 1; len <= n; ++len)
        for (int l = 0; l + len <= n; ++l) printf("| %d..%d | %d |\n", l + 1, l + len, rootOf[l][l + len] + 1);
}
