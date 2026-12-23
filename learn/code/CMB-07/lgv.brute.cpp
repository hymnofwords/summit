#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    auto all = [](pair<int, int> s, pair<int, int> t) {
        vector<vector<pair<int, int>>> out;
        vector<pair<int, int>> cur{s};
        function<void()> go = [&]() {
            auto [x, y] = cur.back();
            if (x == t.first && y == t.second) { out.push_back(cur); return; }
            if (x < t.first) cur.push_back({x + 1, y}), go(), cur.pop_back();
            if (y < t.second) cur.push_back({x, y + 1}), go(), cur.pop_back();
        };
        go();
        return out;
    };
    ll count = 0;
    for (auto& p : all({0, 1}, {n, m + 1}))
        for (auto& q : all({1, 0}, {n + 1, m})) {
            set<pair<int, int>> s(p.begin(), p.end());
            bool ok = true;
            for (auto& v : q) ok &= !s.count(v);
            count += ok;
        }
    cout << count << "\n";
}
