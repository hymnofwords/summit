#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// best profit buying and selling one share per day at most, holding any number: keep the right to regret
ll bestTrade(const vector<ll>& price) {
    priority_queue<ll, vector<ll>, greater<>> bought;
    ll profit = 0;
    for (ll p : price) {
        if (!bought.empty() && bought.top() < p) {
            profit += p - bought.top();
            bought.pop();
            bought.push(p);          // token: lets a later day move this sale to a higher price
        }
        bought.push(p);
    }
    return profit;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    cout << bestTrade(a) << "\n";
}
