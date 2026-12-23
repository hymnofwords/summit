#include <bits/stdc++.h>
using namespace std;
using ll = long long;
map<pair<ll, ll>, bool> E, W;
bool eu(ll a, ll b) {
    if (a > b) swap(a, b);
    if (!a) return false;
    if (auto it = E.find({a, b}); it != E.end()) return it->second;
    bool r = false;
    for (ll t = a; t <= b; t += a) r |= !eu(a, b - t);
    return E[{a, b}] = r;
}
bool wy(ll a, ll b) {
    if (a > b) swap(a, b);
    if (auto it = W.find({a, b}); it != W.end()) return it->second;
    bool r = false;
    for (ll t = 1; t <= b; ++t) {
        if (t <= a) r |= !wy(a - t, b) || !wy(a - t, b - t);
        r |= !wy(a, b - t);
    }
    return W[{a, b}] = r;
}
map<vector<ll>, bool> M;
int K;
bool mo(vector<ll> p) {
    sort(p.begin(), p.end());
    if (auto it = M.find(p); it != M.end()) return it->second;
    bool r = false;
    function<void(size_t, int, vector<ll>&)> go = [&](size_t i, int used, vector<ll>& q) {
        if (r) return;
        if (i == p.size()) {
            if (used && !mo(q)) r = true;
            return;
        }
        for (ll v = 0; v <= p[i]; ++v) if (v == p[i] || used < K) q[i] = v, go(i + 1, used + (v != p[i]), q);
    };
    vector<ll> q = p;
    go(0, 0, q);
    return M[p] = r;
}
int mex(const set<int>& s) { int m = 0; while (s.count(m)) ++m; return m; }
int ka(const string& row, map<string, int>& memo) {
    if (auto it = memo.find(row); it != memo.end()) return it->second;
    set<int> s;
    for (size_t i = 0; i < row.size(); ++i) if (row[i] == '1') {
        string t = row;
        t[i] = '0';
        s.insert(ka(t, memo));
        if (i + 1 < row.size() && t[i + 1] == '1') t[i + 1] = '0', s.insert(ka(t, memo));
    }
    return memo[row] = mex(s);
}
int main() {
    ll a, b;
    int piles, pins, n;
    cin >> a >> b >> K >> piles;
    vector<ll> p(piles);
    for (ll& x : p) cin >> x;
    cin >> pins >> n;
    vector<int> up(n, -1);
    for (int i = 1; i < n; ++i) cin >> up[i];
    map<string, int> memo;
    map<int, int> H;
    function<int(int)> ha = [&](int alive) {
        if (auto it = H.find(alive); it != H.end()) return it->second;
        set<int> s;
        for (int v = 1; v < n; ++v) if (alive >> v & 1) {
            int next = alive & ~(1 << v);
            for (int u = 1; u < n; ++u) if (!(next >> up[u] & 1)) next &= ~(1 << u);
            s.insert(ha(next));
        }
        return H[alive] = mex(s);
    };
    cout << eu(a, b) << " " << wy(a, b) << " " << mo(p) << " " << ka(string(pins, '1'), memo) << " " << ha((1 << n) - 1) << "\n";
}
