// Chain of boxes, teaching version (matrix-chain multiplication in a new dress). Box i is p[i-1] by p[i]; multiplying a box of shape a by b
// with one of shape b by c costs a*b*c and gives a*c. Find the least total cost of multiplying all n boxes in a row.
// Input: n, then n+1 numbers p[0..n].
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
// [region solve]
long long chainCost(const vector<long long>& p) {
    int n = p.size() - 1;                                    // boxes 1..n; box i has shape p[i-1] x p[i]
    // cost[l][r] = least cost of multiplying boxes l..r into one box of shape p[l-1] x p[r].
    vector<vector<long long>> cost(n + 1, vector<long long>(n + 1, 0));
    for (int len = 2; len <= n; ++len) {
        for (int l = 1; l + len - 1 <= n; ++l) {
            int r = l + len - 1;
            long long best = (long long)4e18;
            for (int k = l; k < r; ++k) {                    // the last product joins l..k with k+1..r
                long long join = p[l - 1] * p[k] * p[r];     // shapes p[l-1] x p[k] and p[k] x p[r]
                best = min(best, cost[l][k] + cost[k + 1][r] + join);
            }
            cost[l][r] = best;
        }
    }
    return cost[1][n];
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<long long> p(n + 1);
    for (auto& x : p) cin >> x;
    cout << chainCost(p) << "\n";
}
