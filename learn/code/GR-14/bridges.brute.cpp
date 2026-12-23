#include <bits/stdc++.h>
using namespace std;
using ll = long long;
bool robust(int n, const vector<pair<int, int>>& e) {
    for (size_t skip = 0; skip < e.size() + 1; ++skip) {
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
        int parts = n;
        for (size_t i = 0; i < e.size(); ++i)
            if (i != skip && f(e[i].first) != f(e[i].second)) p[f(e[i].first)] = f(e[i].second), --parts;
        if (parts != 1) return false;
    }
    return true;
}
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b;
    vector<pair<int, int>> all;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) all.push_back({i, j});
    function<bool(int, size_t)> go = [&](int k, size_t from) {
        if (k == 0) return robust(n, e);
        for (size_t i = from; i < all.size(); ++i) {
            e.push_back(all[i]);
            bool ok = go(k - 1, i);
            e.pop_back();
            if (ok) return true;
        }
        return false;
    };
    for (int k = 0;; ++k)
        if (go(k, 0)) {
            cout << k << "\n";
            return 0;
        }
}
