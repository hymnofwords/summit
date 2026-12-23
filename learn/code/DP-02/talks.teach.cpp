// Talk schedule, teaching version: choose talks that do not overlap and leave a gap of g minutes between neighbours.
// Input: n, g, then n lines "start end profit" (start < end). Output: the largest total profit.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
struct Talk { long long start, end, profit; };
// [region solve]
// Sort by end time. best[i] = largest profit using only the first i talks of that order.
// Talk i can follow exactly those earlier talks that end at or before its start minus the gap: a prefix of the sorted order.
long long bestSchedule(vector<Talk> talk, long long gap) {
    sort(talk.begin(), talk.end(), [](const Talk& x, const Talk& y) { return x.end < y.end; });
    int n = talk.size();
    vector<long long> ends(n);
    for (int i = 0; i < n; ++i) ends[i] = talk[i].end;
    vector<long long> best(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        const Talk& t = talk[i - 1];
        int before = upper_bound(ends.begin(), ends.end(), t.start - gap) - ends.begin();   // talks that end early enough
        best[i] = max(best[i - 1], best[before] + t.profit);                                  // skip talk i, or take it
    }
    return best[n];
}
// [endregion]

int main() {
    int n;
    long long g;
    cin >> n >> g;
    vector<Talk> talk(n);
    for (auto& t : talk) cin >> t.start >> t.end >> t.profit;
    cout << bestSchedule(talk, g) << "\n";
}
