#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// unit-time jobs {deadline, profit}: keep the best set that can still be scheduled
ll bestProfit(vector<pair<int, int>> jobs) {
    sort(jobs.begin(), jobs.end());                      // by deadline
    priority_queue<int, vector<int>, greater<>> kept;
    ll total = 0;
    for (auto [deadline, profit] : jobs) {
        kept.push(profit);
        total += profit;
        if ((int)kept.size() > deadline) {               // too many for the slots: drop the cheapest
            total -= kept.top();
            kept.pop();
        }
    }
    return total;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> a(n);
    for (auto& [x, y] : a) cin >> x >> y;
    cout << bestProfit(a) << "\n";
}
