// Splitting a row into blocks, teaching version.
// Input: n and k (1 <= k <= n), then n non-negative integers. Cut the row into exactly k non-empty blocks of
// neighbouring numbers. The cost of a block is the square of the sum of its numbers. Output the smallest total cost.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
long long cheapestSplit(const vector<long long>& a, int k) {
    int n = (int)a.size();
    vector<long long> prefix(n + 1, 0);                      // prefix[i] = sum of the first i numbers
    for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + a[i];
    const long long INF = (1LL << 62);
    // cost[j][i] = smallest cost of cutting the first i numbers into exactly j blocks
    vector<vector<long long>> cost(k + 1, vector<long long>(n + 1, INF));
    cost[0][0] = 0;
    for (int j = 1; j <= k; ++j)
        for (int i = j; i <= n; ++i)
            for (int cut = j - 1; cut < i; ++cut) {          // the last block holds numbers cut+1 .. i
                if (cost[j - 1][cut] == INF) continue;
                long long sum = prefix[i] - prefix[cut];
                cost[j][i] = min(cost[j][i], cost[j - 1][cut] + sum * sum);
            }
    return cost[k][n];
}
// [endregion]

int main() {
    int n, k;
    cin >> n >> k;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    cout << cheapestSplit(a, k) << "\n";
}
