// LNG-02.06 What the common shorthand macros do, written in plain C++20 instead.
// [region modern]
#include <bits/stdc++.h>
using namespace std;

using ll = long long;               // instead of: typedef long long ll;
constexpr int MAXN = 100005;        // instead of: #define N 100005

int main() {
    vector<pair<int, int>> v;
    v.emplace_back(3, 30);          // instead of: v.PB(MP(3, 30));
    v.emplace_back(1, 10);
    v.emplace_back(2, 20);
    ranges::sort(v);                // instead of: sort(all(v));
    for (auto [day, score] : v) {   // instead of: trav(p, v) ... p.F, p.S
        cout << day << " " << score << "\n";
    }
    ll sum = 0;
    for (int i = 0; i < ssize(v); i++) {   // instead of: rep(i, 0, sz(v))
        sum += v[i].second;
    }
    cout << sum << " " << 2 * MAXN << "\n";
}
// [endregion]
