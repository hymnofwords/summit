#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<pair<ll, ll>> t(n);
    for (auto& [a, d] : t) cin >> a >> d;
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    ll best = LLONG_MAX;
    do {
        ll start = 0, change = 0;
        for (int i : p) start = max(start, t[i].first - change), change += t[i].second;
        best = min(best, start);
    } while (next_permutation(p.begin(), p.end()));
    cout << best << "\n";
}
