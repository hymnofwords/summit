#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Fenwick {
    vector<ll> t;
    explicit Fenwick(int n) : t(n + 1, 0) {}
    void add(int i, ll v) { for (++i; i < (int)t.size(); i += i & -i) t[i] += v; }
    ll sum(int i) const { ll s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }   // first i items
};
// for each query (l, r, x): how many of a[l..r] are at most x; queries and values are processed by x
vector<ll> countAtMost(const vector<int>& a, const vector<array<int, 3>>& q) {
    int n = a.size(), m = q.size();
    vector<int> byValue(n), byQuery(m);
    iota(byValue.begin(), byValue.end(), 0);
    iota(byQuery.begin(), byQuery.end(), 0);
    sort(byValue.begin(), byValue.end(), [&](int i, int j) { return a[i] < a[j]; });
    sort(byQuery.begin(), byQuery.end(), [&](int i, int j) { return q[i][2] < q[j][2]; });
    Fenwick f(n);
    vector<ll> answer(m);
    int next = 0;
    for (int id : byQuery) {
        auto [l, r, x] = q[id];
        while (next < n && a[byValue[next]] <= x) f.add(byValue[next++], 1);
        answer[id] = f.sum(r + 1) - f.sum(l);
    }
    return answer;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    vector<array<int, 3>> q(m);
    for (auto& [l, r, x] : q) cin >> l >> r >> x, --l, --r;
    for (ll c : countAtMost(a, q)) cout << c << "\n";
}
