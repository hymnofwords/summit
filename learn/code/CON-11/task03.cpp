#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<int, 4>> road(m);
    for (auto& r : road) cin >> r[0] >> r[1] >> r[2] >> r[3];      // from, to, width, length
    vector<vector<array<int, 3>>> g(n + 1);
    vector<int> widths;
    for (auto [a, b, wide, len] : road) g[a].push_back({b, wide, len}), widths.push_back(wide);
    sort(widths.begin(), widths.end());
    auto shortest = [&](int least) {                  // shortest length using roads at least this wide
        vector<long long> d(n + 1, LLONG_MAX);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> q;
        d[1] = 0, q.push({0, 1});
        while (!q.empty()) {
            auto [dist, v] = q.top();
            q.pop();
            if (dist > d[v]) continue;
            for (auto [u, wide, len] : g[v])
                if (wide >= least && dist + len < d[u]) d[u] = dist + len, q.push({d[u], u});
        }
        return d[n];
    };
    int low = 0, high = (int)widths.size() - 1;
    if (widths.empty() || shortest(widths[0]) == LLONG_MAX) { cout << -1 << "\n"; return 0; }
    while (low < high) {
        int mid = (low + high + 1) / 2;
        if (shortest(widths[mid]) != LLONG_MAX) low = mid;
        else high = mid - 1;
    }
    cout << widths[low] << " " << shortest(widths[low]) << "\n";
}
