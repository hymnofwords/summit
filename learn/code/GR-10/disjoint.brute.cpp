#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int n, m;
vector<pair<int, int>> E;
vector<pair<int, int>> paths;                              // inner vertex mask, edge mask
void walk(int x, int inner, int used) {
    for (int i = 0; i < m; ++i) {
        auto [u, v] = E[i];
        if (u != x || (used >> i & 1)) continue;
        if (v == n - 1) paths.push_back({inner, used | 1 << i});
        else if (v != 0 && !(inner >> v & 1)) walk(v, inner | 1 << v, used | 1 << i);
    }
}
int pick(size_t from, int inner, int used) {
    int best = 0;
    for (size_t i = from; i < paths.size(); ++i)
        if (!(paths[i].first & inner) && !(paths[i].second & used))
            best = max(best, 1 + pick(i + 1, inner | paths[i].first, used | paths[i].second));
    return best;
}
int main() {
    cin >> n >> m;
    E.resize(m);
    for (auto& [u, v] : E) cin >> u >> v, --u, --v;
    walk(0, 0, 0);
    cout << pick(0, 0, 0) << "\n";
}
