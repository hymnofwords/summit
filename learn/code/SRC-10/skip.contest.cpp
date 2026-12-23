#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// best knapsack value of capacity c when one given item is left out, for every item
vector<ll> withoutEach(const vector<pair<int, ll>>& items, int c) {
    int n = items.size();
    vector<ll> answer(n);
    function<void(int, int, vector<ll>)> solve = [&](int lo, int hi, vector<ll> best) {
        if (hi - lo == 1) { answer[lo] = best[c]; return; }        // every other item has been added
        int mid = (lo + hi) / 2;
        auto with = [&](vector<ll> table, int from, int to) {
            for (int i = from; i < to; ++i) {
                auto [w, v] = items[i];
                for (int x = c; x >= w; --x) table[x] = max(table[x], table[x - w] + v);
            }
            return table;
        };
        solve(lo, mid, with(best, mid, hi));
        solve(mid, hi, with(best, lo, mid));
    };
    solve(0, n, vector<ll>(c + 1, 0));
    return answer;
}
// [endregion]
int main() {
    int n, c;
    cin >> n >> c;
    vector<pair<int, ll>> items(n);
    for (auto& [w, v] : items) cin >> w >> v;
    for (ll x : withoutEach(items, c)) cout << x << " ";
    cout << "\n";
}
