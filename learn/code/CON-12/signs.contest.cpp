#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// flip the signs of two neighbours any number of times; largest possible total
ll bestSum(const vector<ll>& a) {
    ll total = 0, smallest = LLONG_MAX;
    int negatives = 0;
    for (ll x : a) {
        total += llabs(x);
        smallest = min(smallest, llabs(x));
        negatives += x < 0;
    }
    return negatives % 2 ? total - 2 * smallest : total;   // parity of negatives never changes
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    cout << bestSum(a) << "\n";
}
