#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// build a simple graph with the given degrees (Havel-Hakimi); false if impossible
bool build(vector<int> degree, vector<pair<int, int>>& edges) {
    int n = degree.size();
    vector<pair<int, int>> rest;
    for (int i = 0; i < n; ++i) rest.push_back({degree[i], i});
    while (!rest.empty()) {
        sort(rest.rbegin(), rest.rend());
        auto [d, v] = rest.front();
        rest.erase(rest.begin());
        if (d > (int)rest.size()) return false;
        for (int i = 0; i < d; ++i) {          // join v to the d largest remaining degrees
            if (rest[i].first == 0) return false;
            --rest[i].first;
            edges.push_back({v, rest[i].second});
        }
    }
    return true;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> d(n);
    for (int& x : d) cin >> x;
    vector<pair<int, int>> e;
    if (build(d, e)) cout << "YES " << e.size() << "\n";
    else cout << "NO\n";
}
