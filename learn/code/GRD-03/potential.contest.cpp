#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// workers in a line pass one item per move to a neighbour until all hold the same number
ll movesToBalance(const vector<ll>& a) {                 // the total is divisible by the size
    ll average = accumulate(a.begin(), a.end(), 0LL) / (ll)a.size(), carried = 0, moves = 0;
    for (ll x : a) {
        carried += x - average;                          // net items that must cross this boundary
        moves += llabs(carried);
    }
    return moves;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    cout << movesToBalance(a) << "\n";
}
