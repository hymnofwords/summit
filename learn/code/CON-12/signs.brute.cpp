#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    set<vector<ll>> seen{a};
    vector<vector<ll>> todo{a};
    ll best = LLONG_MIN;
    while (!todo.empty()) {
        auto v = todo.back();
        todo.pop_back();
        best = max(best, accumulate(v.begin(), v.end(), 0LL));
        for (int i = 0; i + 1 < n; ++i) {
            auto w = v;
            w[i] = -w[i], w[i + 1] = -w[i + 1];
            if (seen.insert(w).second) todo.push_back(w);
        }
    }
    cout << best << "\n";
}
