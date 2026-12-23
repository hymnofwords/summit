#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// number of vertex pairs whose tree distance is at most k
ll closePairs(int n, const vector<vector<int>>& g, int k) {
    vector<char> removed(n, 0);
    vector<int> size(n);
    ll total = 0;
    function<int(int, int)> measure = [&](int v, int from) {
        size[v] = 1;
        for (int to : g[v])
            if (to != from && !removed[to]) size[v] += measure(to, v);
        return size[v];
    };
    function<void(int, int, int, vector<int>&)> depths = [&](int v, int from, int d, vector<int>& out) {
        out.push_back(d);
        for (int to : g[v])
            if (to != from && !removed[to]) depths(to, v, d + 1, out);
    };
    auto pairs = [&](vector<int>& d) {
        sort(d.begin(), d.end());
        ll c = 0;
        for (int i = 0, j = (int)d.size() - 1; i < j;) {
            if (d[i] + d[j] <= k) c += j - i, ++i;
            else --j;
        }
        return c;
    };
    function<void(int)> solve = [&](int root) {
        int count = measure(root, -1), v = root, from = -1;
        for (bool moved = true; moved;) {
            moved = false;
            for (int to : g[v])
                if (to != from && !removed[to] && size[to] * 2 > count) { from = v, v = to, moved = true; break; }
        }
        vector<int> all{0};
        removed[v] = 1;
        for (int to : g[v])
            if (!removed[to]) {
                vector<int> d;
                depths(to, v, 1, d);
                all.insert(all.end(), d.begin(), d.end());
                total -= pairs(d);            // both ends in one branch: the path does not pass through v
            }
        total += pairs(all);
        for (int to : g[v])
            if (!removed[to]) solve(to);
    };
    solve(0);
    return total;
}
// [endregion]
int main() {
    int n, k;
    cin >> n >> k;
    vector<vector<int>> g(n);
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b), g[b].push_back(a);
    }
    cout << closePairs(n, g, k) << "\n";
}
