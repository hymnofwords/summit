#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// for every point, how many other points are <= it in all three coordinates
vector<int> dominated(const vector<array<int, 3>>& p, int limit) {
    int n = p.size();
    map<array<int, 3>, int> same;
    for (auto& q : p) ++same[q];
    vector<array<int, 3>> u;
    vector<int> weight, got;
    for (auto& [q, c] : same) u.push_back(q), weight.push_back(c);      // sorted by first coordinate
    int m = u.size();
    got.assign(m, 0);
    vector<int> tree(limit + 1, 0), order(m);
    auto add = [&](int i, int v) { for (; i <= limit; i += i & -i) tree[i] += v; };
    auto sum = [&](int i) { int s = 0; for (; i > 0; i -= i & -i) s += tree[i]; return s; };
    iota(order.begin(), order.end(), 0);
    function<void(int, int)> solve = [&](int lo, int hi) {
        if (hi - lo < 2) return;
        int mid = (lo + hi) / 2;
        solve(lo, mid), solve(mid, hi);                     // halves come back sorted by the second coordinate
        int i = lo;
        for (int j = mid; j < hi; ++j) {
            while (i < mid && u[order[i]][1] <= u[order[j]][1]) add(u[order[i]][2], weight[order[i]]), ++i;
            got[order[j]] += sum(u[order[j]][2]);
        }
        for (int k = lo; k < i; ++k) add(u[order[k]][2], -weight[order[k]]);
        inplace_merge(order.begin() + lo, order.begin() + mid, order.begin() + hi,
                      [&](int a, int b) { return u[a][1] < u[b][1]; });
    };
    solve(0, m);
    map<array<int, 3>, int> value;
    for (int i = 0; i < m; ++i) value[u[i]] = got[i] + weight[i] - 1;      // identical points count each other
    vector<int> answer(n);
    for (int i = 0; i < n; ++i) answer[i] = value[p[i]];
    return answer;
}
// [endregion]
int main() {
    int n, limit;
    cin >> n >> limit;
    vector<array<int, 3>> p(n);
    for (auto& q : p) cin >> q[0] >> q[1] >> q[2];
    for (int x : dominated(p, limit)) cout << x << " ";
    cout << "\n";
}
