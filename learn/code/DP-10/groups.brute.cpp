#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int n, x;
vector<int> a;
ll teams = 0, pairings = 0;
void go(int i, vector<vector<int>>& g) {
    if (i == n) {
        ll cost = 0;
        bool two = true;
        for (auto& t : g) {
            cost += *max_element(t.begin(), t.end()) - *min_element(t.begin(), t.end());
            two &= t.size() == 2;
        }
        if (cost <= x) ++teams, pairings += two;
        return;
    }
    for (size_t k = 0; k < g.size(); ++k) g[k].push_back(a[i]), go(i + 1, g), g[k].pop_back();
    g.push_back({a[i]});
    go(i + 1, g);
    g.pop_back();
}
int main() {
    cin >> n >> x;
    a.resize(n);
    for (int& v : a) cin >> v;
    vector<vector<int>> g;
    go(0, g);
    cout << teams << " " << pairings << "\n";
}
