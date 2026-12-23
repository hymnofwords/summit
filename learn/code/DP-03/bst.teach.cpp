// Shelf of files, teaching version (optimal binary search tree). Keys 1..n are sorted; key i is looked up w[i] times in total.
// A lookup of a key at depth d (the root has depth 1) costs d. Choose the tree shape that makes the total cost smallest.
// Input: n, then n weights.
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
// [region solve]
long long shelf(const vector<long long>& w) {
    int n = w.size();
    vector<long long> pre(n + 1, 0);                         // pre[i] = w[0] + ... + w[i-1]
    for (int i = 0; i < n; ++i) pre[i + 1] = pre[i] + w[i];
    // cost[l][r] = least total cost for keys l..r (0-based, inclusive) as one tree; an empty range costs 0.
    vector<vector<long long>> cost(n + 2, vector<long long>(n + 2, 0));   // cost[l][r+1] is used for l..r
    for (int len = 1; len <= n; ++len) {
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1;
            long long best = (long long)4e18;
            for (int root = l; root <= r; ++root) {
                long long left = cost[l][root];              // keys l..root-1  (stored at [l][root])
                long long right = cost[root + 1][r + 1];     // keys root+1..r  (stored at [root+1][r+1])
                best = min(best, left + right);
            }
            cost[l][r + 1] = best + (pre[r + 1] - pre[l]);   // every key sinks one level under the new root
        }
    }
    return cost[0][n];
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<long long> w(n);
    for (auto& x : w) cin >> x;
    cout << shelf(w) << "\n";
}
