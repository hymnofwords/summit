#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// contest of length limit: solve as many problems as possible, then with the least total finishing time
pair<int, ll> plan(vector<ll> need, ll limit) {
    sort(need.begin(), need.end());                 // quickest first
    ll now = 0, penalty = 0;
    int solved = 0;
    for (ll t : need) {
        if (now + t > limit) break;
        now += t;
        penalty += now;                             // each solved problem costs its finishing minute
        ++solved;
    }
    return {solved, penalty};
}
// [endregion]
int main() {
    int n;
    ll limit;
    cin >> n >> limit;
    vector<ll> need(n);
    for (ll& t : need) cin >> t;
    auto [solved, penalty] = plan(need, limit);
    cout << solved << " " << penalty << "\n";
}
