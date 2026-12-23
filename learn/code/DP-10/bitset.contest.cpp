#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// which totals up to 100000 can be made from the weights, each used once
int reachableTotals(const vector<int>& w, int target) {
    bitset<100001> can;
    can[0] = 1;
    for (int x : w) can |= can << x;                            // 64 totals per machine word
    return can[target] ? (int)can.count() : -(int)can.count();
}
// [endregion]
int main() {
    int n, t;
    cin >> n >> t;
    vector<int> w(n);
    for (int& x : w) cin >> x;
    cout << reachableTotals(w, t) << "\n";
}
