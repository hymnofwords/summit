#include <bits/stdc++.h>
using namespace std;
using ll = long long;
map<vector<ll>, ll> memo;
ll best(const vector<ll>& a) {
    if (a.size() == 1) return 0;
    if (memo.count(a)) return memo[a];
    ll result = LLONG_MAX;
    for (size_t i = 0; i + 1 < a.size(); ++i) {
        vector<ll> b = a;
        b[i] += b[i + 1];
        b.erase(b.begin() + i + 1);
        result = min(result, a[i] + a[i + 1] + best(b));
    }
    return memo[a] = result;
}
int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    cout << best(a) << "\n";
}
