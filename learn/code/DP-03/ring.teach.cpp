// Ring of piles, teaching version. n piles of stones stand in a circle. Merge two neighbouring piles (the last and the first are neighbours too)
// at a cost equal to the stones in the new pile. Repeat until one pile is left. Find the least total cost.
// Input: n, then n pile sizes.
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
// [region solve]
long long ring(const vector<long long>& a) {
    int n = a.size();
    vector<long long> b(2 * n);                              // the ring written twice, so every window of n piles is a plain interval
    for (int i = 0; i < 2 * n; ++i) b[i] = a[i % n];
    vector<long long> pre(2 * n + 1, 0);
    for (int i = 0; i < 2 * n; ++i) pre[i + 1] = pre[i] + b[i];
    // cost[l][r] = least cost of merging piles l..r of the doubled row into one pile.
    vector<vector<long long>> cost(2 * n, vector<long long>(2 * n, 0));
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len <= 2 * n; ++l) {
            int r = l + len - 1;
            long long best = (long long)4e18;
            for (int k = l; k < r; ++k)                      // the last merge joins l..k with k+1..r
                best = min(best, cost[l][k] + cost[k + 1][r]);
            cost[l][r] = best + (pre[r + 1] - pre[l]);       // and that last merge costs the whole stone count
        }
    }
    long long answer = (long long)4e18;
    for (int start = 0; start < n; ++start)                  // where the ring is cut open
        answer = min(answer, cost[start][start + n - 1]);
    return answer;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    cout << ring(a) << "\n";
}
