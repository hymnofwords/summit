#include <bits/stdc++.h>
using namespace std;
// [region contest]
struct Road { int a, b, price; };

int cheapestPass(int n, int k, const vector<Road>& roads) {
    vector<vector<pair<int, int>>> g(n + 1);
    vector<int> lv{0};
    for (auto [a, b, p] : roads) g[a].push_back({b, p}), g[b].push_back({a, p}), lv.push_back(p);
    sort(lv.begin(), lv.end());
    auto need = [&](int x) {
        vector<int> d(n + 1, INT_MAX);
        deque<int> q{1};
        d[1] = 0;
        while (!q.empty()) {
            int v = q.front();
            q.pop_front();
            for (auto [u, p] : g[v])
                if (int c = d[v] + (p > x); c < d[u]) d[u] = c, p > x ? q.push_back(u) : q.push_front(u);
        }
        return d[n];
    };
    if (need(lv.back()) == INT_MAX) return -1;
    return *partition_point(lv.begin(), lv.end(), [&](int x) { return need(x) > k; });
}
// [endregion]
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<Road> roads(m);
    for (auto& r : roads) cin >> r.a >> r.b >> r.price;
    cout << cheapestPass(n, k, roads) << "\n";
}
