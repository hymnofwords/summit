#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    map<pair<int, int>, ll> memo;
    function<ll(int, int)> go = [&](int i, int held) -> ll {
        if (i == n) return 0;
        auto key = make_pair(i, held);
        if (memo.count(key)) return memo[key];
        ll best = max(go(i + 1, held), go(i + 1, held + 1) - a[i]);
        if (held > 0) best = max(best, go(i + 1, held - 1) + a[i]);
        return memo[key] = best;
    };
    cout << go(0, 0) << "\n";
}
