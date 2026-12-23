#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// fewest unit changes that make the sequence non-decreasing
ll makeSorted(const vector<ll>& a) {
    priority_queue<ll> breaks;                                  // where the slope of the cost function changes
    ll cost = 0;
    for (ll x : a) {
        breaks.push(x);
        if (breaks.top() > x) {
            cost += breaks.top() - x;
            breaks.pop();
            breaks.push(x);
        }
    }
    return cost;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    cout << makeSorted(a) << "\n";
}
