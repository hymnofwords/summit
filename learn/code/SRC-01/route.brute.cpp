#include <bits/stdc++.h>
using namespace std;
// Collects every route first, then filters and measures them.
int main() {
    int n;
    cin >> n;
    vector<vector<int>> d(n, vector<int>(n));
    for (auto& row : d) for (int& x : row) cin >> x;
    int m;
    cin >> m;
    vector<pair<int, int>> rules(m);
    for (auto& r : rules) { cin >> r.first >> r.second; --r.first; --r.second; }
    vector<int> rest;
    for (int i = 1; i < n; ++i) rest.push_back(i);
    vector<vector<int>> routes;
    do {
        vector<int> route = {0};
        route.insert(route.end(), rest.begin(), rest.end());
        routes.push_back(route);
    } while (next_permutation(rest.begin(), rest.end()));
    long long best = LLONG_MAX;
    for (auto& r : routes) {
        bool ok = true;
        for (auto& rule : rules)
            if (find(r.begin(), r.end(), rule.first) > find(r.begin(), r.end(), rule.second)) ok = false;
        if (!ok) continue;
        long long total = 0;
        for (int i = 0; i + 1 < n; ++i) total += d[r[i]][r[i + 1]];
        best = min(best, total);
    }
    cout << (best == LLONG_MAX ? -1 : best) << "\n";
}
