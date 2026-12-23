#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    ll p;
    cin >> n >> m >> p;
    vector<vector<ll>> a(n, vector<ll>(m));
    for (auto& row : a)
        for (ll& v : row) cin >> v;
    set<vector<ll>> span{vector<ll>(m, 0)};
    for (auto& row : a) {
        set<vector<ll>> next;
        for (auto& s : span)
            for (ll k = 0; k < p; ++k) {
                vector<ll> t = s;
                for (int j = 0; j < m; ++j) t[j] = (t[j] + k * row[j]) % p;
                next.insert(t);
            }
        span = next;
    }
    int r = 0;
    for (size_t size = 1; size < span.size(); size *= p) ++r;
    cout << r << "\n";
}
