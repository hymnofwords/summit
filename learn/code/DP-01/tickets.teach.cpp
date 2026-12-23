// Cheapest travel passes, teaching version.
// Input: n, then n different travel days in increasing order, then three prices c1 c7 c30.
// A pass bought on day d covers days d .. d (price c1), d .. d + 6 (price c7) or d .. d + 29 (price c30).
// Output the smallest total price that covers every travel day.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
long long cheapest(const vector<long long>& day, long long c1, long long c7, long long c30) {
    int n = (int)day.size();
    // cost[i] = smallest price that covers the first i travel days
    vector<long long> cost(n + 1, 0);
    int from7 = 0, from30 = 0;       // number of travel days that lie strictly before the window of a 7-day or 30-day pass
    for (int i = 1; i <= n; ++i) {
        long long today = day[i - 1];
        while (day[from7] <= today - 7) ++from7;             // a pass ending today covers days today - 6 .. today
        while (day[from30] <= today - 30) ++from30;
        cost[i] = min({cost[i - 1] + c1, cost[from7] + c7, cost[from30] + c30});
    }
    return cost[n];
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<long long> day(n);
    for (auto& d : day) cin >> d;
    long long c1, c7, c30;
    cin >> c1 >> c7 >> c30;
    cout << cheapest(day, c1, c7, c30) << "\n";
}
