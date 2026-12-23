// LNG-03.03 Example 1, contest version with Learn's template.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region wallet]
void solve() {
    int n;
    cin >> n;
    ll sum = 0, low = 0;
    while (n--) {
        ll x;
        cin >> x;
        sum += x;
        low = min(low, sum);
    }
    cout << sum << " " << low << "\n";
}
// [endregion]

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
