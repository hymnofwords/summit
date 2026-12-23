#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// fewest unit changes (+1 or -1) that make the array non-decreasing
ll flattenCost(const vector<ll>& a) {
    priority_queue<ll> breakpoints;                       // where the slope of the cost function changes
    ll cost = 0;
    for (ll x : a) {
        breakpoints.push(x);
        if (breakpoints.top() > x) {                      // earlier values are pushed down to x
            cost += breakpoints.top() - x;
            breakpoints.pop();
            breakpoints.push(x);
        }
    }
    return cost;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (ll& y : a) cin >> y;
    cout << flattenCost(a) << "\n";
}
