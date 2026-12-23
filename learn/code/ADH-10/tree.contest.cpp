#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// build a tree with the given degrees, or return an empty list if none exists
vector<pair<int, int>> treeWithDegrees(const vector<int>& d) {
    int n = d.size();
    ll total = accumulate(d.begin(), d.end(), 0LL);
    if (total != 2LL * (n - 1) || *min_element(d.begin(), d.end()) < 1) return {};
    vector<int> left = d, inner, leaves;
    for (int i = 0; i < n; ++i) (d[i] > 1 ? inner : leaves).push_back(i);
    vector<pair<int, int>> edges;
    for (int i = 0; i + 1 < (int)inner.size(); ++i) {                     // chain the inner vertices
        edges.push_back({inner[i], inner[i + 1]});
        --left[inner[i]], --left[inner[i + 1]];
    }
    int next = 0;
    for (int v : inner)
        while (left[v] > 0) edges.push_back({v, leaves[next++]}), --left[v];   // hang leaves
    if (inner.empty()) edges.push_back({leaves[0], leaves[1]});
    return edges;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> d(n);
    for (int& x : d) cin >> x;
    auto e = treeWithDegrees(d);
    if (e.empty()) { cout << "NO\n"; return 0; }
    vector<int> deg(n, 0), p(n);
    iota(p.begin(), p.end(), 0);
    auto find = [&](int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; };
    bool ok = (int)e.size() == n - 1;
    for (auto [a, b] : e) {
        ++deg[a], ++deg[b];
        ok &= find(a) != find(b);
        p[find(a)] = find(b);
    }
    cout << (ok && deg == d ? "YES" : "BAD") << "\n";
}
