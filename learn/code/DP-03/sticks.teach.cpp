// Sticks, teaching version. A stick of length L is cut at k marked points. Each cut costs the length of the piece being cut.
// Find the cheapest total cost for making all the cuts, in any order.
// Input: L k, then the k marked positions in increasing order (0 < position < L).
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
// [region solve]
long long cheapestCuts(int L, const vector<int>& cutAt) {
    vector<int> pos;                                        // the walls: 0, every mark, L
    pos.push_back(0);
    for (int c : cutAt) pos.push_back(c);
    pos.push_back(L);
    int m = pos.size();                                     // m = k + 2 walls
    // cost[i][j] = cheapest way to make every mark strictly between wall i and wall j, when the piece pos[i]..pos[j] is cut first.
    vector<vector<long long>> cost(m, vector<long long>(m, 0));
    for (int gap = 2; gap < m; ++gap) {                     // pieces with at least one mark inside
        for (int i = 0; i + gap < m; ++i) {
            int j = i + gap;
            long long best = (long long)4e18;
            for (int mid = i + 1; mid < j; ++mid)           // the mark cut first
                best = min(best, cost[i][mid] + cost[mid][j]);
            cost[i][j] = best + (pos[j] - pos[i]);          // that first cut costs the whole piece
        }
    }
    return cost[0][m - 1];
}
// [endregion]

int main() {
    int L, k;
    cin >> L >> k;
    vector<int> c(k);
    for (auto& x : c) cin >> x;
    cout << cheapestCuts(L, c) << "\n";
}
